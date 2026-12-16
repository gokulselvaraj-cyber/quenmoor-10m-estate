/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandShipmentRepository - generated from the policy administration domain model; maintained by hand since 2000-02-05.
 */
package com.quenmoor.portal.inland;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates inland shipment for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2018-11-05
 */
@Repository
public class InlandShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandShipment> MAPPER = (rs, row) -> {
        InlandShipment entity = new InlandShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public InlandShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandShipment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandShipment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandShipment> findByInlandRef(String inlandRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandShipment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandShipment> findByQuantity(int quantity) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandShipment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandShipment> findByCountryCode(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandShipment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandShipment> findByPriority(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByQuantity2(int quantity) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandShipment> findByPriority2(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByPriority3(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<InlandShipment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandShipment> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<InlandShipment> findByInlandRef2(String inlandRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandShipment> findByInlandRef3(String inlandRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandShipment> findByShipmentNo3(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<InlandShipment> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandShipment> findByCountryCode2(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandShipment> findByPriority4(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByPriority5(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByShipmentNo4(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<InlandShipment> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandShipment> findByInlandRef4(String inlandRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandShipment> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandShipment> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandShipment> findByInlandRef5(String inlandRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandShipment> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandShipment> findByPriority6(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandShipment> findByCountryCode3(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandShipment> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandShipment> findByQuantity3(int quantity) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandShipment> findByPriority7(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandShipment> findByQuantity4(int quantity) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandShipment> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandShipment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandShipment> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandShipment> findByPriority8(int priority) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandShipment> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, INLAND_REF, LIEN_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
