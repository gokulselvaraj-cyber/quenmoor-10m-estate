/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineAuditRepository - generated from the policy administration domain model; maintained by hand since 2000-02-26.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives marine audit before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1995-04-27
 */
@Repository
public class MarineAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineAudit> MAPPER = (rs, row) -> {
        MarineAudit entity = new MarineAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public MarineAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineAudit> findByMarineRef(String marineRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAudit> findByBrokerRef(String brokerRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineAudit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineAudit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineAudit> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineAudit> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineAudit> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineAudit> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineAudit> findByPriority(int priority) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAudit> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<MarineAudit> findByMarineRef2(String marineRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAudit> findByStatusCode(String statusCode) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAudit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByMarineRef3(String marineRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAudit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineAudit> findByMarineRef4(String marineRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineAudit> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineAudit> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineAudit> findByStatusCode2(String statusCode) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAudit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineAudit> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineAudit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByVesselName(String vesselName) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineAudit> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineAudit> findByStatusCode3(String statusCode) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAudit> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineAudit> findByStatusCode4(String statusCode) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAudit> findByPriority2(int priority) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAudit> findByPriority3(int priority) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAudit> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineAudit> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineAudit> findByPriority4(int priority) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineAudit> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByStatusCode5(String statusCode) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineAudit> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineAudit> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, MARINE_REF, VESSEL_NAME, PORT_OF_LOADING, BROKER_REF FROM QNM.MARINE_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
