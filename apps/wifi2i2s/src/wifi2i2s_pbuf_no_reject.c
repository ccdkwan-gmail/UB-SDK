/**
 * @file wifi2i2s_pbuf_no_reject.c
 * @brief
 * @version 0.1
 * @date 2023-01-25
 *
 * @copyright Copyright (c) 2023
 */

#include "wifi2i2s.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_APP
#define BLOCK        "WIFI2I2S"
#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

/* for sockets */
#include "ub_sdk/ub_network.h"

/* for I2S & I2C */
#include "ub_sdk/hal/i2s_hal.h"
#include "ub_sdk/hal/dmac_hal.h"
#include "ub_sdk/pinmux/ub_pinmux.h"
#include "ub_sdk/max98091.h"
#include "ub_sdk/i2c.h"

#include "ub_sdk/ub_timer.h"
#include "ub_sdk/default_timer.h"

/* for parsing WAV header */
#include "ub_sdk/wave.h"

typedef enum {
	WIFI2I2S_STATE_NOINIT = 0,
	WIFI2I2S_STATE_IDLE,
	WIFI2I2S_STATE_BUFFERING,
	WIFI2I2S_STATE_STARTED,
} wifi2i2s_state_t;

#define BYTES_TO_BUFFER_INITIAL (8192 * 3)

/**
 *
 * Globals
 *
 */

#if CONFIG_NETWORK_EN
static int8_t          wifi2i2s_listen_socket_id = -1;
static struct ub_pbuf *wifi2i2s_cur_p            = NULL;
static struct ub_pbuf *wifi2i2s_dma_p            = NULL;
struct ub_netconn     *wifi2i2s_conn_p;
#endif /* LWIP_EN */

static wifi2i2s_state_t wifi2i2s_state;
static wave_params_t    wifi2i2s_wave_params;
static bool             wifi2i2s_abort;

static i2s_config_t  i2s_config_tone;
static dmac_config_t dma_config_tone;

static ub_timer_t *dma_busy_to;

uint32_t total_bytes_rcvd = 0;
uint32_t total_bytes_sent = 0;

uint32_t bytes_to_buffer = BYTES_TO_BUFFER_INITIAL;

/* forward declaration */
/**
 * @brief TCP recv callback
 */
static ub_err_t _wifi2i2s_tcp_recv(void *arg, struct ub_pbuf *p, ub_err_t err);

/**
 * @brief FIFO threshold reached callback
 *
 */
static void _fifo_thre_cb();

static void _wifi2i2s_dma_done_cb();

static void _wifi2i2s_cnx_abort()
{
	wifi2i2s_state = WIFI2I2S_STATE_IDLE;
	network_socket_close(wifi2i2s_conn_p->id);
	wifi2i2s_cur_p  = NULL;
	wifi2i2s_conn_p = NULL;
	wifi2i2s_abort  = false;
	bytes_to_buffer = BYTES_TO_BUFFER_INITIAL;

	i2s_hal_stop();
}

static ub_err_t _wifi2i2s_tcp_recv(void *arg, struct ub_pbuf *p, ub_err_t err)
{
	DBGLOG_TRACE();

	ub_err_t _err;
	uint8_t  _sock_id = *(uint8_t *)arg;

	CPU_CRIT_DECLARE();
	CPU_CRIT_START();

	DBGLOG_INFO("r ");
	DBGLOG_DEBUG("rcvd(0x%p, %dB)\n", p ? ub_pbuf_get_payload(p) : NULL,
	             p ? ub_pbuf_get_len(p) : 0);

	if (wifi2i2s_state == WIFI2I2S_STATE_IDLE) {
		if (!p) {
			DBGLOG_WARNING("NULL pbuf on idle !\n");
			_wifi2i2s_cnx_abort();
			CPU_CRIT_STOP();
			return UB_ERR_OK;
		}

		if (!wave_extract_params(ub_pbuf_get_payload(p),
		                         &wifi2i2s_wave_params)) {
			DBGLOG_WARNING("Extract Error\n");
			app_tcp_recved(_sock_id, ub_pbuf_get_len(p));
			ub_pbuf_free(p);
			CPU_CRIT_STOP();
			return UB_ERR_OK;
		}

		/**
		 * Setup MAX98091
		 */

		i2c_master_init(1, 50, 0);

		if (!max98091_setup(wifi2i2s_wave_params.nsamplespersec,
		                    wifi2i2s_wave_params.wbitspersample)) {
			DBGLOG_WARNING("max setup failed\n");
			app_tcp_recved(_sock_id, ub_pbuf_get_tot_len(p));
			ub_pbuf_free(p);
			CPU_CRIT_STOP();
			return UB_ERR_OK;
		}

		/**
		 * I2S init
		 */

		/* Set I2S PMUX */
		pmux_i2s_conf(I2S_MODE_SLAVE, I2S_XFER_DIR_TX);

		/* pre-defined */
		i2s_config_tone.mode        = I2S_MODE_SLAVE;
		i2s_config_tone.lsb_first   = 0;
		i2s_config_tone.sample_size = wifi2i2s_wave_params.wbitspersample;
		i2s_config_tone.sample_rate = wifi2i2s_wave_params.nsamplespersec;
		i2s_config_tone.ws_invert   = 0;
		i2s_config_tone.sclk_inv    = 0;
		i2s_config_tone.pcm_en      = 0;
		i2s_config_tone.delay1bit   = 0;
		i2s_config_tone.tx_thr      = 8;
		i2s_config_tone.rx_thr      = 8;
		i2s_config_tone.cgen_clk    = 80000000;

		i2s_config_tone.xaction_mode = I2S_XACTION_DMA;
		i2s_config_tone.tmode        = I2S_TMODE_I2S;
		i2s_config_tone.dma_align    = true;

		/* Initialize I2S and CGEN */
		i2s_hal_init(&i2s_config_tone);

		/* Enable DMA intr and assign its handler */
		i2s_hal_intr_enable(I2S_INTR_DMA_DONE, _wifi2i2s_dma_done_cb);

		cpu_enable_intr(CPU_INTR_DMAC);

		/* manipulate pbuf */
		ub_pbuf_set_len(
			p, ub_pbuf_get_len(p) -
				   (wifi2i2s_wave_params.data_start - ub_pbuf_get_payload(p)));

		ub_pbuf_set_tot_len(
			p, ub_pbuf_get_tot_len(p) -
				   (wifi2i2s_wave_params.data_start - ub_pbuf_get_payload(p)));

		memcpy(ub_pbuf_get_payload(p), wifi2i2s_wave_params.data_start,
		       ub_pbuf_get_len(p));

		app_tcp_recved(_sock_id, wifi2i2s_wave_params.data_start -
		                             ub_pbuf_get_payload(p));

		/* change state */
		wifi2i2s_state = WIFI2I2S_STATE_BUFFERING;

		total_bytes_rcvd = 0;
		total_bytes_sent = 0;

		DBGLOG_WARNING("Playing audio (%ld, %d)\n",
		               wifi2i2s_wave_params.nsamplespersec,
		               wifi2i2s_wave_params.wbitspersample);
	}

	/* sanity check for DMA sake */
	if (p) {
		if (ub_pbuf_get_tot_len(p)) {
			/* enqueue to send to I2S */
			if (!wifi2i2s_cur_p) {
				wifi2i2s_cur_p = p;
			} else {
				U_ASSERT(wifi2i2s_cur_p != p, "p=0x%p\n", p);
				ub_pbuf_cat(wifi2i2s_cur_p, p);
			}

			/* populate lengths */
			struct ub_pbuf *_q = p;
			while (ub_pbuf_get_current(_q)) {
				U_ASSERT(ub_pbuf_get_current(_q) != ub_pbuf_get_next(_q),
				         "_q->pbuf=0x%p\n", ub_pbuf_get_current(_q));
				total_bytes_rcvd += ub_pbuf_get_len(_q);
				memcpy(ub_pbuf_get_current(_q), ub_pbuf_get_next(_q),
				       ub_pbuf_get_len(ub_pbuf_get_next(_q)));
			}

			DBGLOG_INFO("e ");
			DBGLOG_DEBUG("enq(0x%p, %dB)\n", ub_pbuf_get_payload(p),
			             ub_pbuf_get_len(p));

			if (wifi2i2s_state == WIFI2I2S_STATE_BUFFERING) {
				if (ub_pbuf_get_tot_len(wifi2i2s_cur_p) >= bytes_to_buffer) {
					_fifo_thre_cb();
					wifi2i2s_state  = WIFI2I2S_STATE_STARTED;
					bytes_to_buffer = 8;
				}
			}
		} else {
			ub_pbuf_free(p);
		}
	} else {
		if (!wifi2i2s_cur_p) {
			DBGLOG_WARNING("tcp_recv: abort\n");
			_wifi2i2s_cnx_abort();
		} else {
			wifi2i2s_abort = true;
		}
	}

	CPU_CRIT_STOP();
	return UB_ERR_OK;
}

static void _wifi2i2s_tcp_err(void *arg, ub_err_t err)
{
	CPU_CRIT_DECLARE();
	CPU_CRIT_START();

	DBGLOG_TRACE();

	DBGLOG_WARNING("err %d\n", err);

	CPU_CRIT_STOP();
}

static void _wifi2i2s_play_next()
{
	/* normal case, play */
	DBGLOG_INFO("p ");
	DBGLOG_DEBUG("play(0x%p, %dB)\n", ub_pbuf_get_payload(wifi2i2s_cur_p),
	             ub_pbuf_get_len(wifi2i2s_cur_p));
	uint32_t _real_sent = dmac_hal_i2s_tx_config_addr_len(
		ub_pbuf_get_payload(wifi2i2s_cur_p), ub_pbuf_get_len(wifi2i2s_cur_p));
	if (_real_sent != ub_pbuf_get_len(wifi2i2s_cur_p)) {
		DBGLOG_WARNING("%u != %d\n", _real_sent,
		               ub_pbuf_get_len(wifi2i2s_cur_p));
	}

	wifi2i2s_dma_p = wifi2i2s_cur_p;

	i2s_hal_start(false);
	ub_timer_start(dma_busy_to);
}

static void _dma_busy_to_cb()
{
	DBGLOG_WARNING("dma_to\n");

	_wifi2i2s_dma_done_cb();
}

static void _wifi2i2s_dma_done_cb()
{
	DBGLOG_TRACE();

	ub_timer_stop(dma_busy_to);

	/* When clearing the interrupt, we should also clear the dma enable
	 * because any write 1 to it will keep triggering it */
	i2s_hal_dmac_stop();

	DBGLOG_DEBUG("dma(0x%p)\n", wifi2i2s_cur_p);

	U_ASSERT(wifi2i2s_cur_p);

	U_ASSERT(wifi2i2s_dma_p == wifi2i2s_cur_p, "%p != %p\n", wifi2i2s_dma_p,
	         wifi2i2s_cur_p);

	total_bytes_sent += ub_pbuf_get_len(wifi2i2s_cur_p);

	U_ASSERT(total_bytes_sent <= total_bytes_rcvd, "%d > %d, %d, %d\n",
	         total_bytes_sent, total_bytes_rcvd,
	         ub_pbuf_get_len(wifi2i2s_cur_p),
	         ub_pbuf_get_tot_len(wifi2i2s_cur_p));

	app_tcp_recved(wifi2i2s_conn_p->id, ub_pbuf_get_len(wifi2i2s_cur_p));

	DBGLOG_INFO("s ");
	DBGLOG_DEBUG("sent(0x%p, %dB)\n", ub_pbuf_get_payload(wifi2i2s_cur_p),
	             ub_pbuf_get_len(wifi2i2s_cur_p));

	/* data in the chain ? */
	struct ub_pbuf *_cur_p  = wifi2i2s_cur_p;
	struct ub_pbuf *_next_p = ub_pbuf_get_next(wifi2i2s_cur_p);
	if (_next_p) {
		/* reference next so that it is not freed */
		ub_pbuf_ref(_next_p);
		/* point to the new head */
		wifi2i2s_cur_p = _next_p;
		/* play the payload */
		_wifi2i2s_play_next();
	} else {
		if (wifi2i2s_abort) {
			DBGLOG_WARNING("dma_cb: abort\n");
			_wifi2i2s_cnx_abort();
		} else {
			DBGLOG_DEBUG("dma_cb: BUFFERING\n");
			wifi2i2s_state = WIFI2I2S_STATE_BUFFERING;
			wifi2i2s_cur_p = NULL;
		}
	}
	/* free only the consumed node */
	uint8_t c = ub_pbuf_free(_cur_p);
	U_ASSERT(1 == c, "c=%d\n", c);
}

static void _fifo_thre_cb()
{
	DBGLOG_TRACE();

	/* start first ever I2S transfer */

	dma_config_tone.contiguous  = 1;
	dma_config_tone.sample_size = i2s_config_tone.sample_size;
	dma_config_tone.interrupt   = 1;
	dma_config_tone.direction   = DMAC_DIR_MEM2PER;

	/* setup i2s DMA */
	i2s_hal_config_dma(1, &dma_config_tone,
	                   ub_pbuf_get_payload(wifi2i2s_cur_p),
	                   ub_pbuf_get_len(wifi2i2s_cur_p));

	DBGLOG_INFO("t ");
	DBGLOG_DEBUG("play(0x%p, %dB)\n", ub_pbuf_get_payload(wifi2i2s_cur_p),
	             ub_pbuf_get_len(wifi2i2s_cur_p));

	wifi2i2s_dma_p = wifi2i2s_cur_p;
	total_bytes_rcvd += ub_pbuf_get_len(wifi2i2s_cur_p);

	/* set direction to TX and enable clock*/
	i2s_hal_start_tx(i2s_config_tone.mode);

	ub_timer_start(dma_busy_to);
}

static ub_err_t _tcp_accept(void *listening_conn, void *conn, ub_err_t err)
{
	DBGLOG_WARNING("Client %p connecting, state = %d, err = %d\n", conn,
	               wifi2i2s_state, err);

	if ((wifi2i2s_state == WIFI2I2S_STATE_IDLE) && (conn) &&
	    (err == UB_ERR_OK)) {
		wifi2i2s_conn_p = (struct ub_netconn *)conn;

		app_tcp_arg(wifi2i2s_conn_p->id, &(wifi2i2s_conn_p->id));

		/* assign callbacks */
		app_tcp_recv(wifi2i2s_conn_p->id,
		             (app_tcp_recv_fn)&_wifi2i2s_tcp_recv);

		app_tcp_err(wifi2i2s_conn_p->id, (app_tcp_err_fn)&_wifi2i2s_tcp_err);

		DBGLOG_WARNING("Client %p connected, state = %d\n", conn,
		               wifi2i2s_state);
		return UB_ERR_OK;
	}

	return UB_ERR_UNSUPPORTED;
}

#define PMU_I2C_SLAVE_ADDR (0x08)

void pmu_conf()
{
	i2c_master_init(1, 50, 0);

	int8_t         reg_addr      = 0;
	int8_t         data          = 0;
	static uint8_t sent_bytes[1] = { 0x01 };
	static uint8_t read_byte     = 0;
	static int8_t  read_num      = 0;

	reg_addr = 0x32;
	i2c_master_byte_send(PMU_I2C_SLAVE_ADDR, 0, reg_addr, 0x20);
	reg_addr = 0x38;
	i2c_master_byte_send(PMU_I2C_SLAVE_ADDR, 0, reg_addr, 0x30);
	reg_addr = 0x4F;
	i2c_master_byte_send(PMU_I2C_SLAVE_ADDR, 0, reg_addr, 0xF);
}

void wifi2i2s_init()
{
	DBGLOG_TRACE();

	pmu_conf();

	default_timer_params_t _params = {
		.value      = 100,
		.period     = 0,
		.resolution = TIMER_RESOLUTION_TU,
	};

	timer_fired_params_t _fired = { .handler = _dma_busy_to_cb,
		                            .arg     = NULL,
		                            .urgent  = true };

	dma_busy_to = default_timer_alloc(&_params, &_fired);

	wifi2i2s_state = WIFI2I2S_STATE_IDLE;
}

void wifi2i2s_start()
{
	DBGLOG_TRACE();

	if (wifi2i2s_state == WIFI2I2S_STATE_NOINIT) {
		wifi2i2s_init();
	}

	/**
	 * Sockets init
	 */
	struct ub_sockaddr_in sockaddraddr_in = { 0 };
	network_config_get_ipv4_addr(&(sockaddraddr_in.sin_addr));

	/* create socket */
	wifi2i2s_listen_socket_id =
		network_socket_create(AF_INET, SOCK_STREAM, IPPROTO_TCP, 0);

	U_ASSERT(wifi2i2s_listen_socket_id >= 0);

	/* bind socket */
	sockaddraddr_in.sin_port = WIFI2I2S_TCP_PORT;

	ub_err_t _err = network_socket_bind(
		wifi2i2s_listen_socket_id, (struct ub_sockaddr *)&sockaddraddr_in);

	U_ASSERT(UB_ERR_OK == _err);

	_err = network_socket_listen(wifi2i2s_listen_socket_id);

	U_ASSERT(UB_ERR_OK == _err);

	app_tcp_accept(wifi2i2s_listen_socket_id, &_tcp_accept);
	network_socket_accept(wifi2i2s_listen_socket_id);
}

void wifi2i2s_deinit()
{
	DBGLOG_TRACE();
#if CONFIG_NETWORK_EN
	network_socket_close(wifi2i2s_listen_socket_id);
	if (dma_busy_to != UB_TIMER_INVALID) {
		ub_timer_free(dma_busy_to);
		UB_TIMER_INVALIDATE(dma_busy_to);
	}
	wifi2i2s_state = WIFI2I2S_STATE_NOINIT;
#endif /* CONFIG_NETWORK_EN */
}
