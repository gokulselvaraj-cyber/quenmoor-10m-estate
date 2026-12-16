/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInspectionRepository - generated from the policy administration domain model; maintained by hand since 2006-03-24.
 */
package com.quenmoor.portal.hull;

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
 * Component that archives hull inspection ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2017-08-21
 */
@Repository
public class HullInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullInspection> MAPPER = (rs, row) -> {
        HullInspection entity = new HullInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public HullInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullInspection> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInspection> findByPriority(int priority) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullInspection> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInspection> findByPriority2(int priority) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullInspection> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByHullRef(String hullRef) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInspection> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullInspection> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullInspection> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullInspection> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByRemarks(String remarks) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInspection> findByInspectionNo(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<HullInspection> findByInspectionNo2(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<HullInspection> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByPriority3(int priority) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullInspection> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullInspection> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullInspection> findByPriority4(int priority) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullInspection> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullInspection> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByApprovedFlag9(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullInspection> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullInspection> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullInspection> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullInspection> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInspection> findByRemarks2(String remarks) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullInspection> findByInspectionNo3(String inspectionNo) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE INSPECTION_NO = ?";
        return jdbc.query(sql, MAPPER, inspectionNo);
    }

    public List<HullInspection> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInspection> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullInspection> findByRemarks3(String remarks) {
        String sql = "SELECT INSPECTION_NO, HULL_REF, PRIORITY, CREATED_TS, APPROVED_FLAG FROM QNM.HULL_INSPECTION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
