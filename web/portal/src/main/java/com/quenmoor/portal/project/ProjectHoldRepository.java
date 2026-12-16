/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectHoldRepository - generated from the policy administration domain model; maintained by hand since 1998-12-26.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles project hold for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2007-07-11
 */
@Repository
public class ProjectHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectHold> MAPPER = (rs, row) -> {
        ProjectHold entity = new ProjectHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public ProjectHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectHold> findByVesselName(String vesselName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectHold> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectHold> findByVesselName2(String vesselName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<ProjectHold> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectHold> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectHold> findByVesselName3(String vesselName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectHold> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectHold> findByProjectRef(String projectRef) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectHold> findByVesselName4(String vesselName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectHold> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectHold> findByPriority(int priority) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectHold> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectHold> findByInsuredName(String insuredName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectHold> findByProjectRef2(String projectRef) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectHold> findByLineCount3(int lineCount) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectHold> findByLineCount4(int lineCount) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectHold> findByPriority2(int priority) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectHold> findByProjectRef3(String projectRef) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectHold> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectHold> findByInsuredName2(String insuredName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectHold> findByPriority3(int priority) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectHold> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectHold> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectHold> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectHold> findByVesselName5(String vesselName) {
        String sql = "SELECT HOLD_NO, PROJECT_REF, SETTLEMENT_DATE, PRIORITY, LINE_COUNT FROM QNM.PROJECT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
