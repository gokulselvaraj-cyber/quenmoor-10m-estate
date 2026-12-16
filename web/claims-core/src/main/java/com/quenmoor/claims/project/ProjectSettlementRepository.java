/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSettlementRepository - generated from the policy administration domain model; maintained by hand since 1999-03-11.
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
 * Component that reconciles project settlement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2000-05-27
 */
@Repository
public class ProjectSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectSettlement> MAPPER = (rs, row) -> {
        ProjectSettlement entity = new ProjectSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public ProjectSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectSettlement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSettlement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectSettlement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSettlement> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSettlement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSettlement> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSettlement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectSettlement> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectSettlement> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectSettlement> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ProjectSettlement> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectSettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ProjectSettlement> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectSettlement> findByProjectRef(String projectRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSettlement> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByProjectRef2(String projectRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSettlement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSettlement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSettlement> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectSettlement> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectSettlement> findBySettlementNo3(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ProjectSettlement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SETTLEMENT_NO, PROJECT_REF, SURVEYOR_REF, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_SETTLEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
