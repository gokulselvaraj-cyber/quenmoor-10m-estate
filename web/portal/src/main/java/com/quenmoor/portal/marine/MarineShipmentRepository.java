/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineShipmentRepository - generated from the policy administration domain model; maintained by hand since 1997-11-15.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts marine shipment so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2001-10-27
 */
@Repository
public class MarineShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineShipment> MAPPER = (rs, row) -> {
        MarineShipment entity = new MarineShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public MarineShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineShipment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineShipment> findByMarineRef(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByMarineRef2(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByPriority(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByLineCount(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineShipment> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByMarineRef3(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<MarineShipment> findByRemarks(String remarks) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineShipment> findByPriority2(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineShipment> findByPriority3(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByRemarks2(String remarks) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineShipment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineShipment> findByMarineRef4(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByPerilCode(String perilCode) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineShipment> findByCountryCode(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineShipment> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByCountryCode2(String countryCode) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineShipment> findByLineCount2(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineShipment> findByPriority4(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByLineCount3(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineShipment> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineShipment> findByPriority5(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByPriority6(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineShipment> findByPriority7(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByPriority8(int priority) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineShipment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineShipment> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByRemarks3(String remarks) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<MarineShipment> findByMarineRef5(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByMarineRef6(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByMarineRef7(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineShipment> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByApprovedFlag9(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByShipmentNo3(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<MarineShipment> findByLineCount4(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineShipment> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineShipment> findByMarineRef8(String marineRef) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineShipment> findByApprovedFlag10(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineShipment> findByApprovedFlag11(boolean approvedFlag) {
        String sql = "SELECT SHIPMENT_NO, MARINE_REF, PRIORITY, SUM_INSURED, GROSS_AMOUNT FROM QNM.MARINE_SHIPMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
