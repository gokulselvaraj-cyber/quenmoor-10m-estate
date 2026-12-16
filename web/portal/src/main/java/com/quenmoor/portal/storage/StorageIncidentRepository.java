/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageIncidentRepository - generated from the policy administration domain model; maintained by hand since 1994-06-24.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens storage incident for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1999-09-10
 */
@Repository
public class StorageIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageIncident> MAPPER = (rs, row) -> {
        StorageIncident entity = new StorageIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public StorageIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageIncident> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByCreatedBy(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByPerilCode(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByInsuredName(String insuredName) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageIncident> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageIncident> findByStorageRef(String storageRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageIncident> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByStatusCode(String statusCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageIncident> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageIncident> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageIncident> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageIncident> findByCreatedBy4(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByInsuredName2(String insuredName) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageIncident> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageIncident> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByPerilCode2(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageIncident> findByStorageRef2(String storageRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageIncident> findByInsuredName3(String insuredName) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<StorageIncident> findByInsuredName4(String insuredName) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageIncident> findByCreatedBy5(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageIncident> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageIncident> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageIncident> findByQuantity(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByPerilCode3(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<StorageIncident> findByQuantity2(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByPerilCode4(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByStorageRef3(String storageRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageIncident> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageIncident> findByStorageRef4(String storageRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageIncident> findByStatusCode2(String statusCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageIncident> findByCreatedBy6(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageIncident> findByStorageRef5(String storageRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageIncident> findByQuantity3(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByCreatedBy7(String createdBy) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageIncident> findByQuantity4(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByQuantity5(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageIncident> findByPerilCode5(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageIncident> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageIncident> findByQuantity6(int quantity) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<StorageIncident> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByPerilCode6(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByInsuredName5(String insuredName) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageIncident> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageIncident> findByPerilCode7(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByPerilCode8(String perilCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageIncident> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageIncident> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageIncident> findByStatusCode3(String statusCode) {
        String sql = "SELECT INCIDENT_NO, STORAGE_REF, INSURED_NAME, TAX_AMOUNT, APPROVED_FLAG FROM QNM.STORAGE_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
