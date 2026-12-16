/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAuditRepository - generated from the policy administration domain model; maintained by hand since 2002-12-01.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates transit audit for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2024-01-05
 */
@Repository
public class TransitAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitAudit> MAPPER = (rs, row) -> {
        TransitAudit entity = new TransitAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public TransitAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitAudit> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByVesselName(String vesselName) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitAudit> findByStatusCode(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findByStatusCode2(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findByStatusCode3(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findByTransitRef(String transitRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAudit> findByTransitRef2(String transitRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAudit> findByBrokerRef(String brokerRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitAudit> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitAudit> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitAudit> findByContactEmail(String contactEmail) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitAudit> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitAudit> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitAudit> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByCreatedBy(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findByTransitRef3(String transitRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAudit> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitAudit> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByCreatedBy2(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findByStatusCode4(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findByCreatedBy3(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAudit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitAudit> findByCreatedBy4(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findByVesselName2(String vesselName) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitAudit> findByTransitRef4(String transitRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAudit> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitAudit> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAudit> findByStatusCode5(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitAudit> findByCreatedBy5(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findByContactEmail2(String contactEmail) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitAudit> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByContactEmail3(String contactEmail) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitAudit> findByStatusCode6(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitAudit> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitAudit> findByStatusCode7(String statusCode) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitAudit> findByContactEmail4(String contactEmail) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitAudit> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitAudit> findByCreatedBy6(String createdBy) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitAudit> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByVesselName3(String vesselName) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitAudit> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAudit> findByContactEmail5(String contactEmail) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, TRANSIT_REF, CANCELLED_FLAG, BROKER_REF, SUM_INSURED FROM QNM.TRANSIT_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

}
