/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCarrierRepository - generated from the policy administration domain model; maintained by hand since 2016-03-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses transit carrier before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2010-09-12
 */
@Repository
public class TransitCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCarrier> MAPPER = (rs, row) -> {
        TransitCarrier entity = new TransitCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public TransitCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCarrier> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCarrier> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCarrier> findByPriority(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByRemarks(String remarks) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitCarrier> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByPriority2(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByTransitRef(String transitRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCarrier> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCarrier> findByPriority3(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByContactEmail(String contactEmail) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCarrier> findByPriority4(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCarrier> findByPriority5(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByTransitRef2(String transitRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<TransitCarrier> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitCarrier> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findByPriority6(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByTransitRef3(String transitRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCarrier> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findByStatusCode(String statusCode) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCarrier> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCarrier> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCarrier> findByPriority7(int priority) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCarrier> findByStatusCode2(String statusCode) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCarrier> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCarrier> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCarrier> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCarrier> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCarrier> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitCarrier> findByStatusCode3(String statusCode) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCarrier> findByRemarks2(String remarks) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitCarrier> findByTransitRef4(String transitRef) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCarrier> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCarrier> findByStatusCode4(String statusCode) {
        String sql = "SELECT CARRIER_NO, TRANSIT_REF, STATUS_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.TRANSIT_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
