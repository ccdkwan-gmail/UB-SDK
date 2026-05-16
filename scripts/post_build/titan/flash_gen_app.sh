#!/bin/bash

TARGET_NAME=$1
FW_ROOT_DIR=$2
FLASH_ENCRYPT=$3

FW_ROOT_SCRIPTS_DIR=$FW_ROOT_DIR/scripts
FW_ROOT_TOOLS_DIR=$FW_ROOT_SCRIPTS_DIR/tools

FW_BUILD_DIR=$PWD
FW_BUILD_REPORTS_DIR=$FW_BUILD_DIR/reports

PARTITION_FILE="$FW_ROOT_SCRIPTS_DIR/partition/ub_titan/partition_table.csv"

app_hdr_start_addr=$(awk -F, '$1 == "app_0" {print $4}' "$PARTITION_FILE")
app_flash_start_addr=$(awk -F, '$1 == "app_0" {print $5}' "$PARTITION_FILE")
cmn_hdr_start_addr=$(awk -F, '$1 == "cpu0_hdr" {print $4}' "$PARTITION_FILE")

my_dir="$(dirname "$0")"

# Function to convert a variable to a formatted hexadecimal string
convert_to_hex() {
    local var="$1"
    local width="$2"
    local var_t
    var_t=$(printf "%0${width}x\n" "$var" | fold -w2 | tac | tr -d "\n" | sed 's/.\{2\}/& /g')
    echo "$var_t"
}

cp $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp
cp $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp

# Get origins
imem_origin="0x$(riscv32-unknown-elf-readelf -S $FW_BUILD_DIR/$TARGET_NAME | grep -o ".iram.vectors.*" | awk '{print $3}')"
dmem_origin=$(riscv32-unknown-elf-readelf -s $FW_BUILD_DIR/$TARGET_NAME | grep -w "_data_start" | awk '{print "0x"$2}')
((dmem_origin = $dmem_origin - 0x40000))
((iram_origin = $imem_origin / 8))
((dram_origin = $dmem_origin / 8))
iram_origin_t=$(convert_to_hex "$iram_origin" 8)
dram_origin_t=$(convert_to_hex "$dram_origin" 8)

# Step 1.b - Get BL imem & dmem origins
#-------------------------------**-----#
true_ilen_dec=$(wc -c $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp | awk '{print  $1}')
true_dlen_dec=$(wc -c $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp | awk '{print  $1}')

((rem_ilen = true_ilen_dec % 16))
if [ $rem_ilen -ne 0 ]; then
    ((true_ilen_dec = $true_ilen_dec + 16 - rem_ilen))
else
    ((true_ilen_dec = $true_ilen_dec + 0))
fi
truncate -s $true_ilen_dec $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp
((true_ilen = $true_ilen_dec / 8))

((rem_dlen = true_dlen_dec % 16))
if [ $rem_dlen -ne 0 ]; then
    ((true_dlen_dec = $true_dlen_dec + 16 - rem_dlen))
else
    ((true_dlen_dec = $true_dlen_dec + 0))
fi
# Add 4 padding bytes
((true_dlen_dec = $true_dlen_dec + 4))
truncate -s $true_dlen_dec $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp

# Add 4 bytes for crc
((true_dlen_dec = $true_dlen_dec + 4))
((true_dlen = $true_dlen_dec / 8))

# Step 6 - Get full RAM size
#--------------------------#
full_size=$((($true_ilen * 8) + ($true_dlen * 8)))
# Transform to the next number divisible by 256
((full_size_align = full_size % 256))
if [ $full_size_align -ne 0 ]; then
    ((full_size = $full_size + 256 - full_size_align))
else
    ((full_size = $full_size + 0))
fi
# ilen & dlen for .flash file
true_ilen_t=$(convert_to_hex "$true_ilen" 4)
true_dlen_t=$(convert_to_hex "$true_dlen" 4)

cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp >merged2
zvar=$(crc32 merged2)
zvar1="${zvar:0:2}"
zvar2="${zvar:2:2}"
zvar3="${zvar:4:2}"
zvar4="${zvar:6:2}"
zvare="$zvar1 $zvar2 $zvar3 $zvar4"
printf "\x$zvar1\x$zvar2\x$zvar3\x$zvar4" >$FW_BUILD_REPORTS_DIR/crc.bin

# Add crc to end of dmem
cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp $FW_BUILD_REPORTS_DIR/crc.bin >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.dmem_bkp_crc
cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.dmem_bkp_crc >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_bin

cmn_hdr_len=0x00001000
cheader_len=8
active_slot=0
bl_sw_reset=0
miniFW_flashed=0
load_main_app=1
ub_custom=0xFF

# crc8 calculation
crc8_tbl=(0 7 14 9 28 27 18 21 56 63 54 49 36 35 42 45 112 119 126 121 108 107 98 101 72 79 70 65 84 83 90 93 224 231 238 233 252 251 242 245 216 223 214 209 196 195 202 205 144 151 158 153 140 139 130 133 168 175 166 161 180 179 186 189 199 192 201 206 219 220 213 210 255 248 241 246 227 228 237 234 183 176 185 190 171 172 165 162 143 136 129 134 147 148 157 154 39 32 41 46 59 60 53 50 31 24 17 22 3 4 13 10 87 80 89 94 75 76 69 66 111 104 97 102 115 116 125 122 137 142 135 128 149 146 155 156 177 182 191 184 173 170 163 164 249 254 247 240 229 226 235 236 193 198 207 200 221 218 211 212 105 110 103 96 117 114 123 124 81 86 95 88 77 74 67 68 25 30 23 16 5 2 11 12 33 38 47 40 61 58 51 52 78 73 64 71 82 85 92 91 118 113 120 127 106 109 100 99 62 57 48 55 34 37 44 43 6 1 8 15 26 29 20 19 174 169 160 167 178 181 188 187 150 145 152 159 138 141 132 131 222 217 208 215 194 197 204 203 230 225 232 239 250 253 244 243)
crc8_cmn_res=0
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($cheader_len & 0xFF)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($cheader_len >> 8)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($active_slot & 0xFF)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($bl_sw_reset & 0xFF)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($miniFW_flashed & 0xFF)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ ($miniFW_flashed >> 8)))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ $load_main_app & 0xFF))]}
crc8_cmn_res=${crc8_tbl[$((($crc8_cmn_res) ^ $ub_custom & 0xFF))]}

cheader_len_t=$(convert_to_hex "$cheader_len" 4)
active_slot_t=$(convert_to_hex "$active_slot" 2)
bl_sw_reset_t=$(convert_to_hex "$bl_sw_reset" 2)
miniFW_flashed_t=$(convert_to_hex "$miniFW_flashed" 4)
load_main_app_t=$(convert_to_hex "$load_main_app" 2)
ub_custom_t=$(convert_to_hex "$ub_custom" 2)

crc8_cmn_res_t=$(convert_to_hex "$crc8_cmn_res" 2)

echo "$cheader_len_t$active_slot_t$bl_sw_reset_t$miniFW_flashed_t$load_main_app_t$ub_custom_t$crc8_cmn_res_t" | xxd -r -p - >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.cheader
srec_cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.cheader -binary -fill 0x00 0x00000000 $cmn_hdr_len -offset $cmn_hdr_start_addr -o $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_cheader -vmem 8 -output-block-size 16

app_hdr_len=0x300 # We only need 0x210 max for now but we have to keep a number modulo winbond page size

((app_flash_start_addr_over_16 = $app_flash_start_addr / 16))
app_flash_start_addr_t=$(convert_to_hex "$app_flash_start_addr_over_16" 4)

reserved1_1=0
reserved2_1=0
rsa_select_1=1
control_byte=$((0xA0 | ($rsa_select_1 << 2) | ($reserved1_1 << 1) | $reserved1_1))
control_byte_t=$(convert_to_hex "$control_byte" 2)

# Step 1.c.ii - CRC8 calculation
#--------------------------------#
crc_res=0
crc_res=${crc8_tbl[$((($crc_res) ^ ($true_ilen & 0xFF)))]}
crc_res=${crc8_tbl[$((($crc_res) ^ ($true_ilen >> 8)))]}
crc_res=${crc8_tbl[$((($crc_res) ^ ($true_dlen & 0xFF)))]}
crc_res=${crc8_tbl[$((($crc_res) ^ ($true_dlen >> 8)))]}
crc_res=${crc8_tbl[$((($crc_res) ^ $control_byte))]}
crc_res_t=$(convert_to_hex "$crc_res" 2)
echo "$true_ilen_t$true_dlen_t$control_byte_t$crc_res_t$iram_origin_t$dram_origin_t$app_flash_start_addr_t" | xxd -r -p - >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header

# SHA512/256 of FW
openssl dgst -sha512-256 -binary -out $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_bin
# Encrypt SHA with private key (digital sig)
openssl rsautl -sign -in $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash -inkey $FW_ROOT_SCRIPTS_DIR/post_build/encryption/cpu0_key.pem -out $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.rsa
# Decrypt to verify Encryption
openssl rsautl -verify -in $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.rsa -pubin -inkey $FW_ROOT_SCRIPTS_DIR/post_build/encryption/cpu0_key.pub -out $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted -raw
tail -c -32 $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted2
mv $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted2 $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted
diff -q -y <(xxd $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted) <(xxd $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash)

#  Append DS to hdr
cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.rsa >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header_tmp
mv $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header_tmp $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header

# Finalize app .hdr
srec_cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_bin -binary -fill 0x00 0x00000000 $full_size -offset $app_flash_start_addr -o $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash -vmem 8 -output-block-size 16
srec_cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header -binary -fill 0x00 0x00000000 $app_hdr_len -offset $app_hdr_start_addr -o $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_header -vmem 8 -output-block-size 16

cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_cheader >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_temp
mv $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_temp $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash
# Append header app
cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_header >$FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_temp
mv $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_temp $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash
sed -i '/\//d' $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash

rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME.iram_bkp
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME.dram_bkp
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.dmem_bkp_crc
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_bin
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.header
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.hash_decrypted
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.cheader
rm -f $FW_BUILD_REPORTS_DIR/crc.bin
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_cheader
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_header
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash_header2
rm -f merged merged2
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.op_header
rm -f $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.op_flash_header

if [ -f "$FW_BUILD_REPORTS_DIR/$TARGET_NAME.flash" ]; then
    cat $FW_BUILD_REPORTS_DIR/$TARGET_NAME\_APP.flash $FW_BUILD_REPORTS_DIR/$TARGET_NAME.flash | sort -n >$FW_BUILD_REPORTS_DIR/FLASH_TARGET.flash
fi

. $my_dir/flash_map_gen.sh

# get % of Flash used
echo ""

# total memory size
total_memory=0x50000
# used memory size
used_memory=$full_size

# percentage used
percentage_used=$((used_memory * 100 / total_memory))

# print the result
echo "Flash memory used for this application: $percentage_used%"
