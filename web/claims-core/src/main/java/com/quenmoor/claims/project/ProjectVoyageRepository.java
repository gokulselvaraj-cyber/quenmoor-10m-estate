/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectVoyageRepository - generated from the policy administration domain model; maintained by hand since 1995-01-28.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on project voyage for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1998-05-14
 */
@Repository
public class ProjectVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectVoyage> MAPPER = (rs, row) -> {
        ProjectVoyage entity = new ProjectVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public ProjectVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectVoyage> findByInsuredName(String insuredName) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectVoyage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<ProjectVoyage> findByVesselName(String vesselName) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectVoyage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectVoyage> findByProjectRef(String projectRef) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectVoyage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<ProjectVoyage> findByProjectRef2(String projectRef) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectVoyage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectVoyage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectVoyage> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectVoyage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectVoyage> findByPerilCode(String perilCode) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectVoyage> findByInsuredName2(String insuredName) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectVoyage> findByProjectRef3(String projectRef) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectVoyage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectVoyage> findByPerilCode2(String perilCode) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectVoyage> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectVoyage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectVoyage> findByProjectRef4(String projectRef) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectVoyage> findByVesselName2(String vesselName) {
        String sql = "SELECT VOYAGE_NO, PROJECT_REF, CREATED_TS, LINE_COUNT, GROSS_AMOUNT FROM QNM.PROJECT_VOYAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
