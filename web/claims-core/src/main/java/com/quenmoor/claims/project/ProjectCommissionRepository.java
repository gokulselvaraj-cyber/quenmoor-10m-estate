/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCommissionRepository - generated from the policy administration domain model; maintained by hand since 2009-03-08.
 */
package com.quenmoor.claims.project;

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
 * Component that enriches project commission when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1994-08-26
 */
@Repository
public class ProjectCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectCommission> MAPPER = (rs, row) -> {
        ProjectCommission entity = new ProjectCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ProjectCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectCommission> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectCommission> findByQuantity(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectCommission> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectCommission> findByProjectRef(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectCommission> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByProjectRef2(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findByProjectRef3(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findByProjectRef4(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByQuantity2(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<ProjectCommission> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<ProjectCommission> findByQuantity3(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findByQuantity4(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectCommission> findByCommissionNo3(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<ProjectCommission> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectCommission> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCommission> findByCommissionNo4(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<ProjectCommission> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByQuantity5(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findByCommissionNo5(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<ProjectCommission> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectCommission> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectCommission> findByQuantity6(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCommission> findByProjectRef5(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCommission> findByQuantity7(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findByProjectRef6(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectCommission> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findByProjectRef7(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectCommission> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectCommission> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByQuantity8(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectCommission> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectCommission> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectCommission> findBySurveyorRef9(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectCommission> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectCommission> findByProjectRef8(String projectRef) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCommission> findByQuantity9(int quantity) {
        String sql = "SELECT COMMISSION_NO, PROJECT_REF, NET_AMOUNT, SUM_INSURED, CREATED_TS FROM QNM.PROJECT_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
