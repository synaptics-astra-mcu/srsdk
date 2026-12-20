// Copyright (c) 2025 Synaptics Incorporated
// SPDX-License-Identifier: Apache-2.0

var group__group__uart__data__structures =
[
    [ "uart_usr_lsr_status_bits_t", "structuart__usr__lsr__status__bits__t.html", [
      [ "busy_not_used", "structuart__usr__lsr__status__bits__t.html#ae6889e7e0d15d82ba7a9be893b1d8474", null ],
      [ "tx_fifo_not_full", "structuart__usr__lsr__status__bits__t.html#a611c313958004cc8122266afa1d93064", null ],
      [ "tx_fifo_empty", "structuart__usr__lsr__status__bits__t.html#abd372eba95ff131b6caaafd1827f9d97", null ],
      [ "rx_fifo_not_empty", "structuart__usr__lsr__status__bits__t.html#ac0e6f45cd87606f913ebb694b35f35ea", null ],
      [ "rx_fifo_full", "structuart__usr__lsr__status__bits__t.html#a64670ced9ceaaf8d9bd1500c1a2cd73f", null ],
      [ "reserved_5", "structuart__usr__lsr__status__bits__t.html#a09f9a659f7d74085830b1366266a7607", null ],
      [ "reserved_6", "structuart__usr__lsr__status__bits__t.html#a10384c9c0f1ca8fdcda26da0d372d81d", null ],
      [ "reserved_7", "structuart__usr__lsr__status__bits__t.html#ab618c21294f9df973e74847d8a8d3345", null ],
      [ "data_ready", "structuart__usr__lsr__status__bits__t.html#ab6393d6877fc0e457375a61a9bb6f53c", null ],
      [ "overrun_error", "structuart__usr__lsr__status__bits__t.html#a81b1880d59ef10fecee39ed407eb795c", null ],
      [ "parity_error", "structuart__usr__lsr__status__bits__t.html#ac20511b0e8b6d0ec340c7460b77dbb6b", null ],
      [ "framing_error", "structuart__usr__lsr__status__bits__t.html#a2cb69bd2382dce2afe999f1444d98c0b", null ],
      [ "break_detected", "structuart__usr__lsr__status__bits__t.html#a1eb66ed0795a151592bd63f2d71cd48f", null ],
      [ "thr_empty", "structuart__usr__lsr__status__bits__t.html#a9274c3d61fbbfec3060cc6f280fe3067", null ],
      [ "tx_empty", "structuart__usr__lsr__status__bits__t.html#a7d67657a911adbe901bd1561e8f5de70", null ],
      [ "rx_fifo_error", "structuart__usr__lsr__status__bits__t.html#a2e64c9a5c5db8d4c9afe560da0889255", null ]
    ] ],
    [ "uart_hw_status_t", "structuart__hw__status__t.html", [
      [ "uart_status", "structuart__hw__status__t.html#a7c362a333ea6f4d6889b5093c0cf717f", null ],
      [ "tx_busy", "structuart__hw__status__t.html#a7aa0ee96070458a3485698bbe50100d0", null ],
      [ "rx_busy", "structuart__hw__status__t.html#a7fc44b1a619c4860f19adcbdc6b5685c", null ]
    ] ],
    [ "uart_config_t", "structuart__config__t.html", [
      [ "parity", "structuart__config__t.html#a8eef548606b698b16b893dcd8b2b3e1b", null ],
      [ "char_len", "structuart__config__t.html#ad7e87d7aa66461201d8acba0905fc2e7", null ],
      [ "stop_bits", "structuart__config__t.html#a8ac7006e17594389c5ad3a74d893ba63", null ],
      [ "flow_control", "structuart__config__t.html#a1e2044943d3f4679cb502f5229728e2e", null ],
      [ "baud_rate", "structuart__config__t.html#a988fe3be69cba628a241033f1b16f35e", null ]
    ] ],
    [ "uart_put_config_t", "structuart__put__config__t.html", [
      [ "put_buff", "structuart__put__config__t.html#a9be5b14149f068e7c31cf19c0f919273", null ],
      [ "num", "structuart__put__config__t.html#a101a3566ffb117a712235e4b4aaf9776", null ],
      [ "callback", "structuart__put__config__t.html#a1e6dcc4335f56d1fd9e46f1cb991a1a5", null ],
      [ "user_data", "structuart__put__config__t.html#ac4d9eb8731e1e210f1316a56bf0103f8", null ],
      [ "wait_for_tx_fifo_drain", "structuart__put__config__t.html#a6d5f125b2ae57c9185e0ccc636ba1272", null ]
    ] ],
    [ "uart_get_config_t", "structuart__get__config__t.html", [
      [ "get_buff", "structuart__get__config__t.html#ab457ee5565df7723dd2017ade4ee7a0d", null ],
      [ "num", "structuart__get__config__t.html#a3e47310e87c76a58ab3ba2029ef03f7d", null ],
      [ "callback", "structuart__get__config__t.html#ab41479651d79d682adb4eb94a13e9a1a", null ],
      [ "user_data", "structuart__get__config__t.html#af53df3b5e3a686e4b511605673ef8970", null ]
    ] ],
    [ "uart_cb_t", "group__group__uart__data__structures.html#ga7d90e6119e17cd70f34447f0889e2b35", null ]
];