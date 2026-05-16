#ifndef SDK_UB_PUB_SUBS_H
#define SDK_UB_PUB_SUBS_H

#include "ub_sdk/ub_pub_subs/ub_pub_subs_types.h"

#include "ub_sdk/debug/ubi_assert.h"
#include "ub_sdk/config/active_config.h"

#if CONFIG_PUBSUB_EN
/**
 * @brief Register to a topic using a callback function
 *
 * @param topic_id The topic index
 * @param cb The callback function that will be executed upon publish
 * @return pub_subs_registration_t
 * @note The registration is used as an identifier to unregister from a topic
 */
user_pubsubs_registration_t
	user_pub_subs_register(user_pubsubs_topic_id_t topic_id, void *listener,
                           user_pubsubs_topic_handler_t cb);

/**
 * @brief Unregister from a topic using the registration identifier
 *
 * @param topic_id The topic index
 * @param registration The registration identifier gotten from
 * user_pub_subs_register
 * @return ub_err_t UB_ERR_OK if success
 * @return ub_err_t UB_ERR_FAILURE if failed
 */
ub_err_t user_pubsubs_unregister(user_pubsubs_topic_id_t     topic_id,
                                 user_pubsubs_registration_t registration);

#else /* CONFIG_PUBSUB_EN */
#define user_pub_subs_register(...) \
	(U_ASSERT(0, "CONFIG_PUBSUB_EN is disabled.\n"))
#define user_pubsubs_unregister(...) \
	(U_ASSERT(0, "CONFIG_PUBSUB_EN is disabled.\n"))

#endif /* CONFIG_PUBSUB_EN */
#endif /* SDK_UB_PUB_SUBS_H */
