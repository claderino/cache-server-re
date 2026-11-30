#!/usr/bin/env python3
"""Byte-exact oracle regression batch for game-port handlers.

Each case sends one request and compares the FULL raw frame (including the
2-byte length) against bytes captured from the original daemon on 20401.
All cases here are deterministic — no timestamps or DB-derived values.
"""
import socket, struct, sys

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 20301

def frame(cmd, payload=b''):
    body = struct.pack('<H', cmd) + payload
    return struct.pack('<H', len(body) + 2) + body

def wstr(s):
    return struct.pack('<H', len(s)) + s.encode('utf-16le')

def u64q(v): return struct.pack('<Q', v)

def contract_uniform_payload(base=28, uni=28, rec=28, pay=1, limit=10, name='probe', guild=4):
    b = struct.pack('<QQQ', 0xABCD, guild, 86)
    b += struct.pack('<H', len(name)) + name.encode('utf-16le')
    b += struct.pack('<I', limit)
    b += struct.pack('<H', base) + bytes(((i % 256) + 1) for i in range(base))
    b += struct.pack('<H', uni) + bytes((0x51 + i) % 256 for i in range(uni))
    b += struct.pack('<H', rec) + b''.join(struct.pack('<I', 1001 + i) for i in range(rec))
    b += struct.pack('<H', pay) + struct.pack('<IHI', 823410, 1, 100)
    return b

def frag2(cmd, flag1=4, flag2=0, data=b'\x00\x00'):
    """Two fragments: FIRST announces total data length, END closes it."""
    def one(f):
        payload = struct.pack('<H', cmd) + struct.pack('<I', f & 0xffffffff) + data
        return struct.pack('<H', len(payload) + 2) + payload
    return ('RAW', one(flag1) + one(flag2))

def frag2_values(cmd, values):
    """Two fragments carrying a full u64 value list as the reassembled payload."""
    data = b''.join(struct.pack('<Q', v) for v in values)
    def one(f):
        payload = struct.pack('<H', cmd) + struct.pack('<I', f) + data
        return struct.pack('<H', len(payload) + 2) + payload
    return ('RAW', one(len(data)) + one(0))

# name: (cmd, payload builder, expected full frame hex)
CASES = {
    'retrieve_faction_stats': (7, lambda: b'',
        '210008000300003200000000000000011a00000000000000021d00000000000000'),
    'create_guild_invalid': (113, lambda: struct.pack('<QQ', 2, 999999) + bytes([1, 0]) + wstr('x') + u64q(1) + wstr('y') + struct.pack('<iiii', 1, 2, 3, 4),
        '2800730002000000000000003f420f00000000000100010078000100000000000000010079006400'),
    'delete_guild_invalid': (116, lambda: struct.pack('<QQQ', 2, 0, 161),
        '1e00760002000000000000000000000000000000a1000000000000006500'),
    'join_guild_invalid': (119, lambda: struct.pack('<QQQ', 2, 990124, 161) + bytes([0]) + u64q(1),
        '200079000200000000000000ac1b0f0000000000a10000000000000000016600'),
    'retrieve_post_brief_invalid': (62, lambda: struct.pack('<QQ', 2, 999999),
        '1600400002000000000000003f420f00000000003600'),
    'check_post_capacity': (52, lambda: struct.pack('<QQ', 2, 161),
        '0c0035000200000000000000'),
    'post_count_invalid': (59, lambda: struct.pack('<QQ', 2, 999999),
        '16003d0002000000000000003f420f00000000003400'),
    'builder_right_ok': (34, lambda: struct.pack('<QQ', 2, 161),
        '260023000200000000000000a100000000000000070041006e0061006e0061006e0061000000'),
    'builder_right_bad': (34, lambda: struct.pack('<QQ', 2, 999999),
        '1600240002000000000000003f420f00000000001f00'),
    'read_post_invalid': (80, lambda: struct.pack('<QQQQ', 2, 2, 0, 0),
        '1f005200020000000000000002000000000000000000000000000000003a00'),
    'retrieve_post_invalid': (65, lambda: struct.pack('<QQQQ', 2, 2, 0, 0),
        '1f004300020000000000000002000000000000000000000000000000003700'),
    'detach_attachment_invalid': (68, lambda: struct.pack('<QQQQQ', 2, 2, 0, 0, 0),
        '270046000200000000000000020000000000000000000000000000000000000000000000003e00'),
    'archive_post_invalid': (83, lambda: struct.pack('<QQQQ', 2, 2, 0, 0),
        '1f005500020000000000000002000000000000000000000000000000005700'),
    'mark_post_type_invalid': (86, lambda: struct.pack('<QQQQ', 2, 2, 0, 0),
        '1f005800020000000000000002000000000000000000000000000000004e00'),
    'subtract_pawn_invalid': (46, lambda: struct.pack('<QQQ', 2, 0, 0) + bytes([0]) + u64q(0) + struct.pack('<q', 0),
        '0e00300002000000000000002500'),
    'restore_pawn_invalid': (49, lambda: struct.pack('<QQ', 2, 0) + bytes([0, 0]) + struct.pack('<Qq', 0, 0),
        '0e00330002000000000000002600'),
    'guild_notify_invalid': (131, lambda: struct.pack('<QQ', 2, 0) + wstr('hello'),
        '16008500020000000000000000000000000000006c00'),
    'flagbearer_invalid': (110, lambda: struct.pack('<QQQ', 2, 0, 0) + bytes([1]) + struct.pack('<QQI', 0, 0, 0),
        '1700700002000000000000000000000000000000000400'),
    'make_craft_invalid': (161, lambda: struct.pack('<Q', 2) + wstr('x') + struct.pack('<QQ', 0, 0) + struct.pack('<iihi', 0, 0, 0, 0),
        '1a00a30002000000000000000100780000000000000000007d00'),
    'take_ranking_invalid': (107, lambda: struct.pack('<QQQQ', 2, 0, 0, 0) + struct.pack('<iHHiq', 0, 0, 0, 0, 0),
        '15006d000200000000000000000000000000000000'),
    'load_guild_list_invalid': (89, lambda: u64q(0xffffffffffffffff),
        '06005b006100'),
    'ranking_log_invalid': (101, lambda: struct.pack('<HQ', 0, 0),
        '060067000400'),
    'register_uniform_invalid': (188, lambda: struct.pack('<QQQH', 2, 0, 0, 0),
        '1e00be000200000000000000000000000000000000000000000000008b00'),
    'put_uniform_invalid': (191, lambda: struct.pack('<QQQi', 2, 0, 0, 0),
        '1e00c1000200000000000000000000000000000000000000000000008d00'),
    'load_guild_member_invalid': (92, lambda: u64q(0),
        '0e005e0000000000000000006200'),
    'load_guild_contents_invalid': (95, lambda: u64q(0),
        '0e00610000000000000000006300'),
    # cmd 101: count + searchKey; one deterministic guild ranking-log row seeded
    # in BlGame01_RE (PlayerType=2, fixed RegistrationTime).
    'guild_ranking_log_list': (101, lambda: struct.pack('<H', 100) + u64q(0),
        '800066007800000001005e0100000000791e156f9365000000000102030600000000000000090054006500730074004700750069006c0064006400000000000000c80000000000000003000000000000000000000600000000000000090054006500730074004700750069006c0064000700730075006d006d00610072007900'),
    'guild_ranking_log_empty': (101,
        lambda: struct.pack('<H', 100) + u64q(2195786293319827806),
        '0a006600020000000000'),
    # LeaveGuild (122) failure paths: invalid parameters and proc failure.
    'leave_guild_invalid': (122,
        lambda: struct.pack('<QQQQ', 2, 0, 0, 0),
        '1f007c00020000000000000000000000000000000000000000000000006700'),
    'leave_guild_proc_fail': (122,
        lambda: struct.pack('<QQQ', 2, 6, 171) + bytes([7, 8]) + struct.pack('<Q', 99),
        '1f007c0002000000000000000600000000000000ab00000000000000630300'),
    # ReportPostDetachmentResult (71) decompose failure: compact failure ack.
    'report_post_detach_invalid': (71,
        lambda: struct.pack('<QQQQ', 2, 0, 0, 0),
        '270049000200000000000000000000000000000000000000000000000001000000000000000200'),
    # UpdateSeasonContentsGuildCombatRecord (104) short payload: no reply.
    'update_guild_combat_invalid': (104,
        lambda: struct.pack('<QQQQ', 2, 0, 0, 0), 'NONE'),
    # UpdateGuildLevel (128) invalid-parameter failure ack.
    'update_guild_level_invalid': (128,
        lambda: struct.pack('<QQQQ', 2, 0, 0, 0),
        '210082000200000000000000000000000000000000000000000000000000006a00'),
    'update_guild_level_valid': (128,
        lambda: struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', 0) + bytes([1]) + struct.pack('<H', 0),
        '210082000200000000000000ab0000000000000006000000000000000000016a00'),
    'update_guild_level_named': (128,
        lambda: struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', 6) + 'Auriel'.encode('utf-16le') + bytes([1]) + struct.pack('<H', 0),
        '2d0082000200000000000000ab0000000000000006000000000000000600410075007200690065006c00016a00'),
    'update_guild_level_proc': (128,
        lambda: struct.pack('<QQQ', 2, 171, 6) + struct.pack('<H', 6) + 'Auriel'.encode('utf-16le') + bytes([1]) + struct.pack('<H', 1) + struct.pack('<ihi', 1, 2, 3),
        '2d0082000200000000000000ab0000000000000006000000000000000600410075007200690065006c00010300'),
    # Fragment-based craft commands: non-fragment payload -> no reply.
    'contract_guild_craft_invalid': (149, lambda: struct.pack('<QQQQ', 2, 0, 0, 0), 'NONE'),
    'donate_craft_normal_invalid': (155, lambda: struct.pack('<QQQQ', 2, 0, 0, 0), 'NONE'),
    'donate_craft_brand_invalid': (158, lambda: struct.pack('<QQQQ', 2, 0, 0, 0), 'NONE'),
    'take_guild_craft_invalid': (167, lambda: struct.pack('<QQQQ', 2, 0, 0, 0), 'NONE'),
    # Valid two-fragment payloads: 149 replies, the other three sync-fail silently.
    'contract_guild_craft_frag': (149,
        lambda: frag2_values(149, (2, 6, 171, 100)),
        '1e0097001600000002000000000000000600000000000000000076000000'),
    'donate_craft_normal_frag': (155,
        lambda: frag2_values(155, (2, 6, 171, 100)), 'NONE'),
    'donate_craft_brand_frag': (158,
        lambda: frag2_values(158, (2, 6, 171, 100)), 'NONE'),
    'take_guild_craft_frag': (167,
        lambda: frag2_values(167, (2, 6, 171, 100)), 'NONE'),
    # Previously generated-only handlers that closed the session on failure.
    'register_pawn_invalid': (37, lambda: struct.pack('<QQQQ', 2, 0, 0, 0),
        '16002700020000000000000000000000000000000200'),
    'insert_cache_invalid': (12, lambda: struct.pack('<QQQQ', 2, 0, 0, 0),
        '1f000e000200000000000000000000000000000000000000f67f0000080000'),
    'insert_cache_field_echo': (12,
        lambda: struct.pack('<QQQB', 2, 6, 1, 2) + struct.pack('<H', 0),
        '1f000e000200000000000000060000000000000002000000f67f0000080600'),
    'restore_pawn_invalid_entry': (49, lambda: struct.pack('<QQQQ', 2, 6, 171, 1),
        '0e00330002000000000000000200'),
    # RetrieveCharacterInfo (31): invalid-name, unknown-name and success.
    'retrieve_char_bad_name': (31, lambda: struct.pack('<QQQQ', 2, 6, 171, 1),
        '1100210002000000000000000000001c00'),
    'retrieve_char_unknown': (31,
        lambda: struct.pack('<Q', 2) + struct.pack('<H', 6) + 'NoSuch'.encode('utf-16le') + struct.pack('<Q', 1),
        '1d002100020000000000000006004e006f005300750063006800011d00'),
    'retrieve_char_ok': (31,
        lambda: struct.pack('<Q', 2) + struct.pack('<H', 6) + 'Auriel'.encode('utf-16le') + struct.pack('<Q', 1),
        '2500200002000000000000000600410075007200690065006c0001ab00000000000000791e'),
    'deposit_bank_by_manager_invalid': (143,
        lambda: struct.pack('<QQQQ', 2, 6, 171, 1), 'NONE'),
    'cancel_pawn_invalid': (40, lambda: struct.pack('<QQQQ', 2, 6, 171, 1),
        '16002a00020000000000000006000000000000000200'),
    'check_post_capacity_invalid': (52, lambda: struct.pack('<QQQQ', 2, 6, 171, 1),
        '0e00360002000000000000000300'),
    'assent_guild_craft_invalid': (152, lambda: struct.pack('<QQQQ', 2, 6, 171, 1), 'NONE'),
    'abandon_guild_craft_invalid': (170, lambda: struct.pack('<QQQQ', 2, 6, 171, 1), 'NONE'),
    # Empty-payload decompose-failure paths from the reliable command sweep.
    'load_guild_list_empty_req': (89, lambda: b'', '06005b000200'),
    'load_guild_contents_empty_req': (95, lambda: b'', 'NONE'),
    'withdraw_bank_empty_req': (146, lambda: b'', 'NONE'),
    'finish_guild_craft_empty_req': (164, lambda: b'', 'NONE'),
    'abandon_uniform_empty_req': (179, lambda: b'', 'NONE'),
    'make_uniform_empty_req': (182, lambda: b'', 'NONE'),
    'finish_uniform_empty_req': (185, lambda: b'', 'NONE'),
    # Short-payload echo paths: the original echoes the second qword.
    'register_pawn_short_echo': (37, lambda: struct.pack('<QQ', 2, 171),
        '160027000200000000000000ab000000000000000200'),
    'register_pawn_long_generic_failure': (37,
        lambda: struct.pack('<8Q', 2, 6, 171, 100, 1, 1, 0, 0),
        '16002700020000000000000006000000000000002000'),
    'cancel_pawn_short_echo': (40, lambda: struct.pack('<QQ', 2, 171),
        '16002a000200000000000000ab000000000000000200'),
    'restore_pawn_invalid_count': (49, lambda: struct.pack('<QQ', 2, 171),
        '0e00330002000000000000002700'),
    'restore_pawn_repeat_multi': (49,
        lambda: struct.pack('<QQH', 2, 20, 3) +
                (bytes([2]) + struct.pack('<Q', 777775) + bytes([4])) * 3,
        '0c0032000200000000000000'),
    'restore_pawn_repeat_mixed': (49,
        lambda: struct.pack('<QQH', 2, 20, 3) +
                (bytes([2]) + struct.pack('<Q', 777775) + bytes([4])) +
                (bytes([9]) + struct.pack('<Q', 1) + bytes([1])) +
                (bytes([1]) + struct.pack('<Q', 0) + bytes([1])),
        '0c0032000200000000000000'),
    'restore_pawn_repeat_type7': (49,
        lambda: struct.pack('<QQH', 2, 20, 1) + bytes([7]) + struct.pack('<Q', 5) + bytes([6]),
        '0c0032000200000000000000'),
    'restore_pawn_invalid_owner': (49, lambda: struct.pack('<QQ', 2, 0),
        '0e00330002000000000000002600'),
    'abandon_guild_uniform_invalid': (179,
        lambda: struct.pack('<QQQQ', 2, 0, 1, 1),
        '2600b50002000000000000000000000000000000010000000000000001000000000000008700'),
    'abandon_guild_uniform_not_leader': (179,
        lambda: struct.pack('<QQQQ', 2, 4, 1, 999),
        '2600b500020000000000000004000000000000000100000000000000e7030000000000000300'),
    'abandon_guild_uniform_no_guild': (179,
        lambda: struct.pack('<QQQQ', 2, 999, 1, 1),
        '2600b5000200000000000000e703000000000000010000000000000001000000000000000300'),
    'load_uncompleted_warehouse_success': (204,
        lambda: struct.pack('<QQ', 2, 6),
        '1a00cd0012000000020000000000000006000000000000000000'),
    'load_uncompleted_warehouse_zero_pc': (204,
        lambda: struct.pack('<QQ', 2, 0),
        '1600ce0002000000000000000000000000000000b000'),
    'load_uncompleted_warehouse_short': (204, lambda: struct.pack('<Q', 2), 'NONE'),
    'load_uncompleted_warehouse_negative_pc': (204,
        lambda: struct.pack('<QQ', 2, 0xFFFFFFFFFFFFFFFF),
        '1600ce000200000000000000ffffffffffffffff0300'),
    'contract_uniform_base27': (173, lambda: contract_uniform_payload(base=27), 'NONE'),
    'contract_uniform_uni29': (173, lambda: contract_uniform_payload(uni=29), 'NONE'),
    'contract_uniform_rec0': (173, lambda: contract_uniform_payload(rec=0), 'NONE'),
    'contract_uniform_pay11': (173, lambda: contract_uniform_payload(pay=11), 'NONE'),
    'contract_uniform_limit0': (173, lambda: contract_uniform_payload(limit=0),
        '1e00af00cdab000000000000040000000000000056000000000000008300'),
    'contract_uniform_empty_name': (173, lambda: contract_uniform_payload(name=''),
        '1e00af00cdab000000000000040000000000000056000000000000008300'),
    'contract_uniform_no_guild': (173, lambda: contract_uniform_payload(guild=999),
        '1e00af00cdab000000000000e70300000000000056000000000000000300'),
    'pre_load_season_invalid': (225, lambda: struct.pack('<QQ', 2, 0),
        '1600e300020000000000000000000000000000000400'),
    'pre_load_season_negative_pc': (225, lambda: struct.pack('<QQ', 2, 0xFFFFFFFFFFFFFFFB),
        '1600e3000200000000000000fbffffffffffffff0300'),
    'pre_load_season_success': (225, lambda: struct.pack('<QQ', 2, 171),
        '3d00e200350000000200000000000000ab000000000000000100010100110000000000000011000000000000000000000001000000d0fb01006e2a0200'),
    'pre_load_season_short': (225, lambda: struct.pack('<Q', 2), 'NONE'),
    'load_raid_dungeon_list': (251, lambda: struct.pack('<QQ', 2, 6),
        '0a00fc00020000000000'),
    'retrieve_pc_data_no_cache': (207,
        lambda: bytes([7]) + struct.pack('<QQ', 6, 2),
        '1700d10007060000000000000002000000000000000200'),
    'retrieve_pc_data_short': (207, lambda: bytes([7]) + struct.pack('<Q', 6), 'NONE'),
    'load_mileage_retry_list': (248, lambda: struct.pack('<QQ', 2, 6),
        '0a00f900020000000000'),
    'change_appearance_short': (213,
        lambda: struct.pack('<QQ', 2, 6),
        '1e00d7000200000000000000060000000000000000000000000000000200'),
    'change_appearance_bad_count': (213, lambda: b'\x02' * 64,
        '1e00d700020202020202020202020202020202020202020202020202a500'),
    'change_sex_bad_count': (216, lambda: b'\x02' * 64,
        '1e00da00020202020202020202020202020202020202020202020202a600'),
    'change_race_bad_count': (219, lambda: b'\x02' * 64,
        '1e00dd00020202020202020202020202020202020202020202020202a900'),
    'retrieve_closet_item_no_item': (231, lambda: b'\x02' * 64,
        '1200e9000202020202020202020202029c00'),
    'retrieve_closet_item_invalid': (231,
        lambda: struct.pack('<QQhh', 2, 0, 1, 1),
        '1200e9000200000000000000010001009b00'),
    'rename_character_short': (222,
        lambda: struct.pack('<QQQ', 2, 6, 171),
        '1e00e00002000000000000000600000000000000ab000000000000000200'),
    'load_character_mileage_retry_list': (245, lambda: struct.pack('<QQ', 2, 6),
        '1200f6000a00000002000000000000000000'),
    'load_character_mileage_retry_short': (245, lambda: struct.pack('<Q', 2), 'NONE'),
    'bind_raid_dungeon_zero_data': (254, lambda: struct.pack('<QIQ', 2, 0, 171),
        '060000010300'),
    'bind_raid_dungeon_zero_exp': (254, lambda: struct.pack('<QIQ', 2, 6, 0),
        '060000010300'),
    'bind_raid_dungeon_short': (254, lambda: struct.pack('<Q', 2), 'NONE'),
    'finish_mileage_deposit_failure': (243, lambda: struct.pack('<QQ', 2, 6), 'NONE'),
    'fail_mileage_deposit_failure': (244, lambda: struct.pack('<QI', 2, 6), 'NONE'),
    'update_raid_dungeon_failure': (257, lambda: b'\x02' * 64, '060003010300'),
    'update_raid_dungeon_short': (257, lambda: struct.pack('<QQ', 2, 6), 'NONE'),
    'recover_weapon_appearance_success': (263, lambda: struct.pack('<QQ', 2, 6),
        '0c0008010200000000000000'),
    'recover_weapon_appearance_invalid': (263, lambda: struct.pack('<QQ', 2, 0),
        '0e0009010200000000000000b900'),
    'retry_take_ranking_success': (272, lambda: struct.pack('<QQ', 2, 6),
        '1400110102000000000000000600000000000000'),
    'retry_take_ranking_invalid': (272, lambda: struct.pack('<QQ', 2, 0),
        '1600120102000000000000000000000000000000be00'),
    'retry_take_ranking_db_fail': (272,
        lambda: struct.pack('<QQ', 2, 0xFFFFFFFFFFFFFFFF),
        '160012010200000000000000ffffffffffffffff0300'),
    'load_ranking_log_success': (275, lambda: struct.pack('<QQ', 2, 6),
        '1a00140112000000020000000000000006000000000000000000'),
    'load_ranking_log_invalid': (275, lambda: struct.pack('<QQ', 2, 0),
        '1600150102000000000000000000000000000000bf00'),
    'load_ranking_log_short': (275, lambda: struct.pack('<Q', 2),
        '16001501020000000000000000000000000000000200'),
    'update_duel_bot_score_update': (285,
        lambda: struct.pack('<QQ', 2, 171) + struct.pack('<hh', 1, 1) + bytes([0]) +
                struct.pack('<hh', 6, 3) + bytes(range(1, 21)),
        '0c001e010200000000000000'),
    'update_duel_bot_score_invalid': (285,
        lambda: struct.pack('<QQ', 2, 0) + struct.pack('<hh', 1, 1) + bytes([0]) +
                struct.pack('<hh', 6, 3) + bytes(range(1, 21)),
        '0e001f010200000000000000c300'),
    'update_duel_bot_score_short': (285,
        lambda: struct.pack('<QQ', 2, 171) + struct.pack('<hh', 1, 1), 'NONE'),
    'abort_craft_db_fail': (300, lambda: struct.pack('<QQQ', 2, 6, 171),
        '1e002e0102000000000000000600000000000000ab000000000000000300'),
    'abort_craft_invalid': (300, lambda: struct.pack('<QQQ', 2, 0, 777),
        '1e002e010200000000000000000000000000000009030000000000000400'),
    'join_craft_union_success': (303,
        lambda: struct.pack('<QQ', 2, 6) + bytes([2]) + struct.pack('<H', 10),
        '150030010200000000000000060000000000000002'),
    'join_craft_union_invalid': (303,
        lambda: struct.pack('<QQ', 2, 0) + bytes([1]) + struct.pack('<H', 1),
        '1700310102000000000000000000000000000000011600'),
    'leave_craft_union_success': (306, lambda: struct.pack('<QQ', 2, 6) + bytes([1]),
        '150033010200000000000000060000000000000001'),
    'leave_craft_union_invalid': (306, lambda: struct.pack('<QQ', 2, 0) + bytes([1]),
        '1700340102000000000000000000000000000000011600'),
    'recover_uncompleted_craft_success': (309,
        lambda: struct.pack('<QQ', 2, 6) + struct.pack('<h', 100),
        '1400360102000000000000000600000000000000'),
    'recover_uncompleted_craft_invalid': (309,
        lambda: struct.pack('<QQ', 2, 0) + struct.pack('<h', 100),
        '16003701020000000000000000000000000000000400'),
    'retry_duelbot_reward_success': (291, lambda: struct.pack('<QQ', 2, 6),
        '1400240102000000000000000600000000000000'),
    'retry_duelbot_reward_invalid': (291, lambda: struct.pack('<QQ', 2, 0),
        '1600250102000000000000000000000000000000c700'),
    'retry_achievement_reward_success': (342, lambda: struct.pack('<QQ', 2, 6),
        '1400570102000000000000000600000000000000'),
    'retry_achievement_reward_short': (342, lambda: struct.pack('<Q', 2),
        '16005801020000000000000000000000000000000400'),
    'tencent_load_guild_member_publisher': (312, lambda: struct.pack('<QQ', 2, 6),
        '0e003a0102000000000000000200'),
    'tencent_load_qq_group_member': (315, lambda: struct.pack('<QQ', 2, 6),
        '0e003d0102000000000000000200'),
    'tencent_retrieve_qqid': (318, lambda: struct.pack('<QQ', 2, 6),
        '10004001020000000000000000000200'),
    'tencent_create_guild': (321, lambda: struct.pack('<QQ', 2, 6),
        '2c00430102000000000000000600000000000000000000000000000000000000000000000000000000000200'),
    'tencent_join_guild': (324, lambda: struct.pack('<QQ', 2, 6),
        '28004601020000000000000006000000000000000000000000000000000000000000000000000200'),
    'tencent_binding_qq_group': (327, lambda: struct.pack('<QQ', 2, 6),
        '270049010200000000000000060000000000000000000000000000000000000000000000000200'),
    'tencent_unbinding_qq_group': (330, lambda: struct.pack('<QQ', 2, 6),
        '26004c0102000000000000000600000000000000000000000000000000000000000000000200'),
    'tencent_change_qq_subscription': (333, lambda: struct.pack('<QQ', 2, 6),
        '1f004f01020000000000000006000000000000000000000000000000000200'),
    'finish_take_achievement_failure': (339, lambda: b'\x02' * 64,
        '120055010202020202020202020202020300'),
    'deposit_guild_bank_manager_proc_fail': (143,
        lambda: struct.pack('<QQ', 2, 171) + wstr('TestGuild') + struct.pack('<I', 1),
        '160091000200000000000000ab000000000000000300'),
    'deposit_guild_bank_manager_bad_item_level': (143,
        lambda: struct.pack('<QQQQQ', 2, 6, 171, 1, 100),
        '16009100020000000000000006000000000000007200'),
    # Two-stage decomposers: the leading fields are read separately.
    'unload_character_no_pccache': (28,
        lambda: struct.pack('<QQ', 2, 171),
        '16001e000200000000000000ab000000000000001b00'),
    'take_ranking_reward_short_ack': (107,
        lambda: struct.pack('<QQQQ', 2, 6, 171, 100),
        '15006d0002000000000000000600000000000000ab'),
    'take_ranking_reward_bad_item_count': (107,
        lambda: struct.pack('<QQ', 2, 171) + wstr('TestGuild') + struct.pack('<QQQ', 6, 1, 100),
        'NONE'),
    'make_guild_craft_long_name_no_reply': (161,
        lambda: struct.pack('<QQQQ', 2, 6, 171, 100),
        'NONE'),
    # Repeated C-record payloads (signed-id / high-bit validation paths).
    'init_season_two_records': (4,
        lambda: struct.pack('<H', 2) + struct.pack('<Bhhiii', 1, 1, 1, 100, 200, 150) * 2,
        '060006000400'),
    'detach_post_insert_highid': (74,
        lambda: struct.pack('<H', 2) + struct.pack('<Bhhiii', 1, 1, 1, 100, 200, 150) * 2,
        '16004c000200010100010064000000c8000000964500'),
    'withdraw_guild_bank_highid': (146,
        lambda: struct.pack('<H', 2) + struct.pack('<Bhhiii', 1, 1, 1, 100, 200, 150) * 2,
        '160094000200010100010064000000c8000000967400'),
    'ranking_log_signed_count': (101, lambda: b'\xff' * 64, '060067000400'),
    'guild_bank_deposit_all_ones': (143, lambda: b'\xff' * 64,
        '16009100ffffffffffffffffffffffffffffffff7200'),
    'make_guild_uniform_highid': (182,
        lambda: struct.pack('<H', 2) + struct.pack('<Bhhiii', 1, 1, 1, 100, 200, 150) * 2,
        '1e00b8000200010100010064000000c80000009600000001010001008900'),
    'make_guild_craft_partial_decompose': (161,
        lambda: struct.pack('<QQQQQ', 2, 6, 171, 1, 100),
        '1800a3000200000000000000000000000100000000007d00'),
    'update_flag_bearer_signed_type': (110,
        lambda: struct.pack('<QQQQQ', 2, 6, 171, 1, 100),
        '1700700002000000000000000600000000000000ab0400'),
    'leave_guild_zero_reason': (122,
        lambda: struct.pack('<QQQQQ', 2, 6, 171, 1, 100),
        '1f007c0002000000000000000600000000000000ab00000000000000006700'),
    'assent_guild_craft_invalid_sweep': (152,
        lambda: struct.pack('<QQQQQ', 2, 6, 171, 1, 100),
        '28009a0002000000000000000600000000000000ab00000000000000000000000000640000007800'),
    # ReportPostDetachmentResult: q B q q q B (result flag gates the ack).
    'hello_zero_port_reason5': (1,
        lambda: struct.pack('<8Q', 2, 6, 171, 100, 1, 1, 0, 0),
        '060003000500'),
    'init_season_zero_count': (4, lambda: struct.pack('<i', 0), '04000500'),
    'init_season_bad_record': (4,
        lambda: struct.pack('<8Q', 2, 6, 171, 100, 1, 1, 0, 0),
        '060006000400'),
    'cancel_pawn_long_reserved_echo': (40,
        lambda: struct.pack('<8Q', 2, 6, 171, 100, 1, 1, 0, 0),
        '16002a00020000000000000006000000000000000300'),
    'report_post_detachment_no_pc': (71,
        lambda: struct.pack('<QBQQQB', 2, 1, 6, 171, 1, 1),
        '270049000200000000000000010600000000000000ab0000000000000001000000000000005400'),
    'report_post_detachment_invalid_param': (71,
        lambda: struct.pack('<QBQQQB', 2, 2, 6, 171, 1, 1),
        '270049000200000000000000020600000000000000ab0000000000000001000000000000005300'),
    'create_character_empty_req': (16, lambda: b'', 'NONE'),
    'retrieve_post_brief_empty_req': (62, lambda: b'',
        '14003e0008000000000000006600020000000000'),
    'retrieve_post_empty_req': (65, lambda: b'',
        '1f004300660002000000000000080000000000000001000000000000000200'),
    'retrieve_post_count_empty_req': (59, lambda: b'',
        '16003d00000000000000000083200100f77f00000200'),
    'withdraw_bank_invalid': (146, lambda: struct.pack('<QQ', 2, 0) + struct.pack('<iHq', 100, 1, 0),
        '16009400020000000000000000000000000000007400'),
    # LoadGuildList (89): no guilds above key, and invalid (negative) key.
    'load_guild_list_empty': (89, lambda: u64q(990138),
        '0a005a00020000000000'),
    # Multi-fragment (FIRST total=4, END=0) reassembled transaction failures.
    'deposit_bank_frag': (140, lambda: frag2(140),
        '26008e001e00000000000000000000000000000000000000000000000000000000005c000000'),
    'donate_uniform_frag': (176, lambda: frag2(176),
        '2c00b2002400000000000000000000000000000000000000000000000000000000000000000000005c000000'),
    'increase_quota_frag': (197, lambda: frag2(197),
        '2400c7001c0000000000000000000000000000000000000000000000000000005c000000'),
    'deliver_post_frag': (55, lambda: frag2(55),
        '0e00390000000000000000002c00'),
    # Non-degenerate payload: reply echoes tid/guildId/pcId from the request.
    'increase_quota_frag_values': (197,
        lambda: frag2_values(197, (2, 6, 171, 100)),
        '2400c7001c00000002000000000000000600000000000000ab000000000000005c000000'),
    'deposit_bank_frag_values': (140,
        lambda: frag2_values(140, (2, 6, 171, 100)), 'NONE'),
    'donate_uniform_frag_values': (176,
        lambda: frag2_values(176, (2, 6, 171, 100)), 'NONE'),
}

def recv_raw(sock, timeout=3):
    sock.settimeout(timeout)
    head = b''
    while len(head) < 2:
        c = sock.recv(2 - len(head))
        if not c: return None
        head += c
    total = struct.unpack('<H', head)[0]
    data = b''
    while len(data) < total - 2:
        c = sock.recv(total - 2 - len(data))
        if not c: return None
        data += c
    return head + data

passed = 0
for name, (cmd, build, expected) in CASES.items():
    try:
        s = socket.create_connection(('127.0.0.1', PORT), 3)
        built = build()
        if isinstance(built, tuple) and built and built[0] == 'RAW':
            s.sendall(built[1])
        else:
            s.sendall(frame(cmd, built))
        got = recv_raw(s)
        s.close()
    except Exception as e:
        if name in ('retrieve_faction_stats', 'check_post_capacity'):
            print('DEBUG', name, type(e).__name__, str(e))
        got = None
    g = got.hex() if got else 'NONE'
    ok = g == expected
    passed += ok
    print(('PASS' if ok else 'FAIL'), name, '' if ok else f'got={g} want={expected}')

print(f'ORACLE BATCH: {passed}/{len(CASES)} PASS')
sys.exit(0 if passed == len(CASES) else 1)
