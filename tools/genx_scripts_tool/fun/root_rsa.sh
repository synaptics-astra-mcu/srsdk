#!/bin/bash

# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0



in_modulus=${1}
out_store=${2}
out_hash=${3}

tmp_modulus_openssl=${in_modulus}.txt
tmp_modulus_openssl_strip=${in_modulus}.txt.strip

openssl rsa -pubin -in ${in_modulus} -modulus -noout -out ${tmp_modulus_openssl}
cut -f 2 -d = ${tmp_modulus_openssl} > ${tmp_modulus_openssl_strip}
xxd -r -p ${tmp_modulus_openssl_strip} > ${out_store}

openssl dgst -sha384 -binary -out ${out_hash} ${out_store}

rm ${tmp_modulus_openssl}
rm ${tmp_modulus_openssl_strip}
