#ifndef __INC_WHAD_DOT15D4_H
#define __INC_WHAD_DOT15D4_H

#include "types.h"

#define DOT15D4_PACKET_MAX_SIZE  (255)

#ifdef __cplusplus
extern "C" {
#endif

/*********************************
 * Zigbee domain
 ********************************/

typedef enum {
    WHAD_DOT15D4_UNKNOWN=0,
    WHAD_DOT15D4_SET_NODE_ADDRESS=dot15d4_Message_set_node_addr_tag,
    WHAD_DOT15D4_SNIFF=dot15d4_Message_sniff_tag,
    WHAD_DOT15D4_JAM=dot15d4_Message_jam_tag,
    WHAD_DOT15D4_NRG_DETECTION=dot15d4_Message_ed_tag,
    WHAD_DOT15D4_SEND=dot15d4_Message_send_tag,
    WHAD_DOT15D4_SEND_RAW=dot15d4_Message_send_raw_tag,
    WHAD_DOT15D4_END_DEVICE_MODE=dot15d4_Message_end_device_tag,
    WHAD_DOT15D4_ROUTER_MODE=dot15d4_Message_router_tag,
    WHAD_DOT15D4_COORD_MODE=dot15d4_Message_coordinator_tag,
    WHAD_DOT15D4_START=dot15d4_Message_start_tag,
    WHAD_DOT15D4_STOP=dot15d4_Message_stop_tag,
    WHAD_DOT15D4_MITM_MODE=dot15d4_Message_mitm_tag,
    WHAD_DOT15D4_JAMMED=dot15d4_Message_jammed_tag,
    WHAD_DOT15D4_NRG_DETECTION_SAMPLE=dot15d4_Message_ed_sample_tag,
    WHAD_DOT15D4_RAW_PDU_RECEIVED=dot15d4_Message_raw_pdu_tag,
    WHAD_DOT15D4_PDU_RECEIVED=dot15d4_Message_pdu_tag,

    /* TSCH related commands, included in version 3. */
    WHAD_DOT15D4_CONFIG_TSCH=dot15d4_Message_config_tsch_tag, 
    WHAD_DOT15D4_SEND_IN_SLOT=dot15d4_Message_send_in_slot_tag, 
    WHAD_DOT15D4_ADD_LINK=dot15d4_Message_add_link_tag, 
    WHAD_DOT15D4_DEL_LINK=dot15d4_Message_del_link_tag, 
    WHAD_DOT15D4_UPDATE_SUPERFRAME=dot15d4_Message_update_superframe_tag, 
    WHAD_DOT15D4_DEL_SUPERFRAME=dot15d4_Message_del_superframe_tag, 
    WHAD_DOT15D4_SET_CHANNEL_MAP=dot15d4_Message_set_chm_tag, 
    WHAD_DOT15D4_NWK_KEY=dot15d4_Message_set_nwk_key_tag,

    /* TSCH related notifications, included in version 3. */
    WHAD_DOT15D4_DISCOVERED_COMMUNICATION = dot15d4_Message_discovered_comm_tag
} whad_dot15d4_msgtype_t;

typedef enum {
    WHAD_DOT15D4_ADDR_SHORT=dot15d4_AddressType_SHORT,
    WHAD_DOT15D4_ADDR_EXTENDED=dot15d4_AddressType_EXTENDED
} whad_dot15d4_addr_type_t;

typedef enum {
    WHAD_DOT15D4_MITM_REACTIVE=dot15d4_Dot15d4MitmRole_REACTIVE_JAMMER,
    WHAD_DOT15D4_MITM_CORRECTOR=dot15d4_Dot15d4MitmRole_CORRECTOR
} whad_dot15d4_mitm_role_t;


typedef enum {
    WHAD_DOT15D4_LINK_TYPE_NORMAL=dot15d4_LinkType_NORMAL,
    WHAD_DOT15D4_LINK_TYPE_DISCOVERY=dot15d4_LinkType_DISCOVERY,
    WHAD_DOT15D4_LINK_TYPE_BROADCAST=dot15d4_LinkType_BROADCAST,
    WHAD_DOT15D4_LINK_TYPE_JOIN=dot15d4_LinkType_JOIN
} whad_dot15d4_link_type_t;

typedef enum {
    WHAD_DOT15D4_LINK_OPTIONS_UNKNOWN=dot15d4_LinkOptions_UNKNOWN,
    WHAD_DOT15D4_LINK_OPTIONS_SHARED=dot15d4_LinkOptions_SHARED,
    WHAD_DOT15D4_LINK_OPTIONS_RECEIVE=dot15d4_LinkOptions_RECEIVE,
    WHAD_DOT15D4_LINK_OPTIONS_TRANSMIT=dot15d4_LinkOptions_TRANSMIT,
} whad_dot15d4_link_options_t;

typedef struct {
    uint32_t superframe_id;
    uint16_t src;
    uint32_t time_slot;
    uint32_t channel_offset;
    uint16_t neighbor;
    whad_dot15d4_link_options_t options;
    whad_dot15d4_link_type_t type;
} whad_dot15d4_add_link_params_t;

typedef struct {
    whad_dot15d4_addr_type_t type;
    uint64_t address;
} whad_dot15d4_address_t;

typedef struct {
    uint8_t bytes[DOT15D4_PACKET_MAX_SIZE];
    int length;
} whad_dot15d4_packet_t;

typedef struct {
    uint32_t channel;
    whad_dot15d4_packet_t packet;
    uint32_t fcs;
} whad_dot15d4_send_params_t;


typedef struct {
    uint64_t slot;
    uint32_t wait_offset;
    whad_dot15d4_packet_t packet;
    uint32_t fcs;
} whad_dot15d4_send_in_slot_params_t;

typedef struct {
    uint32_t timestamp;
    uint32_t sample;
} whad_dot15d4_ed_sample_t;

/**
 * Zigbee PduReceived and RawPduReceived parameters 
 **/

typedef struct {
    uint32_t channel;
    bool has_rssi;
    int32_t rssi;
    bool has_timestamp;
    uint32_t timestamp;
    bool has_fcs_validity;
    bool fcs_validity;
    uint32_t fcs;
    bool has_lqi;
    uint32_t lqi;

    /* TSCH-related fields */
    bool has_asn;
    uint64_t asn;
    
    bool has_start_of_slot_timestamp;
    uint32_t start_of_slot_timestamp;
    
    bool has_time_slot;
    uint64_t time_slot;

    bool has_base_channel_frequency;
    uint32_t base_channel_frequency;

    bool has_number_of_channels;
    uint32_t number_of_channels;
    
    bool has_channel_spacing;
    uint32_t channel_spacing;

    whad_dot15d4_packet_t packet;
} whad_dot15d4_recvd_packet_t;

whad_dot15d4_msgtype_t whad_dot15d4_get_message_type(Message *p_message);


whad_result_t whad_dot15d4_set_node_address(Message *p_message, whad_dot15d4_address_t *p_addr);
whad_result_t whad_dot15d4_set_node_address_parse(Message *p_message, whad_dot15d4_address_t *p_addr);
whad_result_t whad_dot15d4_sniff(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_sniff_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_jam(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_jam_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_energy_detect(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_energy_detect_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_send(Message *p_message, uint32_t channel, uint8_t *p_packet, int length);
whad_result_t whad_dot15d4_send_parse(Message *p_message, whad_dot15d4_send_params_t *p_params);
whad_result_t whad_dot15d4_send_raw(Message *p_message, uint32_t channel, uint8_t *p_packet, int length, uint32_t fcs);
whad_result_t whad_dot15d4_send_raw_parse(Message *p_message, whad_dot15d4_send_params_t *p_params);

whad_result_t whad_dot15d4_end_device_mode(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_end_device_mode_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_router_mode(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_router_mode_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_coord_mode(Message *p_message, uint32_t channel);
whad_result_t whad_dot15d4_coord_mode_parse(Message *p_message, uint32_t *p_channel);
whad_result_t whad_dot15d4_mitm_mode(Message *p_message, whad_dot15d4_mitm_role_t role);
whad_result_t whad_dot15d4_mitm_mode_parse(Message *p_message, whad_dot15d4_mitm_role_t *p_role);

whad_result_t whad_dot15d4_start(Message *p_message);
whad_result_t whad_dot15d4_stop(Message *p_message);

whad_result_t whad_dot15d4_jammed(Message *p_message, uint32_t timestamp);
whad_result_t whad_dot15d4_jammed_parse(Message *p_message, uint32_t *p_timestamp);
whad_result_t whad_dot15d4_energy_detect_sample(Message *p_message, uint32_t timestamp,
                                               uint32_t sample);
whad_result_t whad_dot15d4_energy_detect_sample_parse(Message *p_message, whad_dot15d4_ed_sample_t *p_sample);
whad_result_t whad_dot15d4_raw_pdu_received(Message *p_message, whad_dot15d4_recvd_packet_t *p_packet);
whad_result_t whad_dot15d4_raw_pdu_received_parse(Message *p_message, whad_dot15d4_recvd_packet_t *p_packet);
whad_result_t whad_dot15d4_pdu_received(Message *p_message, whad_dot15d4_recvd_packet_t *p_packet);
whad_result_t whad_dot15d4_pdu_received_parse(Message *p_message, whad_dot15d4_recvd_packet_t *p_packet);

/* TSCH related commands, included in version 3. */
whad_result_t whad_dot15d4_config_tsch(Message *p_message, bool enabled); 
whad_result_t whad_dot15d4_config_tsch_parse(Message *p_message, bool* p_enabled); 
whad_result_t whad_dot15d4_send_in_slot(Message *p_message, uint64_t slot, uint32_t wait_offset, whad_dot15d4_packet_t packet);
whad_result_t whad_dot15d4_send_in_slot_parse(Message *p_message, whad_dot15d4_send_in_slot_params_t *p_params);
whad_result_t whad_dot15d4_add_link(Message *p_message, whad_dot15d4_add_link_params_t params);
whad_result_t whad_dot15d4_add_link_parse(Message *p_message, whad_dot15d4_add_link_params_t *p_params);
whad_result_t whad_dot15d4_del_link(Message *p_message, uint32_t superframe_id, uint32_t time_slot, uint32_t channel_offset);
whad_result_t whad_dot15d4_del_link_parse(Message *p_message, uint32_t *p_superframe_id, uint32_t *p_time_slot, uint32_t *p_channel_offset);
whad_result_t whad_dot15d4_update_superframe(Message *p_message, uint32_t superframe_id, uint32_t number_of_slots, uint32_t flags, uint64_t asn);
whad_result_t whad_dot15d4_update_superframe_parse(Message *p_message, uint32_t *p_superframe_id, uint32_t *p_number_of_slots, uint32_t *p_flags, uint64_t *p_asn);
whad_result_t whad_dot15d4_del_superframe(Message *p_message, uint32_t superframe_id);
whad_result_t whad_dot15d4_del_superframe_parse(Message *p_message, uint32_t *p_superframe_id);
whad_result_t whad_dot15d4_set_chm(Message *p_message, uint32_t channel_map);
whad_result_t whad_dot15d4_set_chm_parse(Message *p_message, uint32_t *p_channel_map);
whad_result_t whad_dot15d4_discovered_comm(Message *p_message, uint64_t slot, uint32_t offset, uint8_t *p_packet, uint32_t length);
whad_result_t whad_dot15d4_discovered_comm_parse(Message *p_message, uint64_t *p_slot, uint32_t *p_offset, uint8_t *p_packet, uint32_t *p_length);
whad_result_t whad_dot15d4_set_network_key(Message *p_message, const uint8_t *key);
whad_result_t whad_dot15d4_set_network_key_parse(Message *p_messsage, uint8_t *key);
#ifdef __cplusplus
}
#endif

#endif /* __INC_WHAD_DOT15D4_H */
