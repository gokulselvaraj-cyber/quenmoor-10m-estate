/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectClauseRepository - generated from the policy administration domain model; maintained by hand since 2010-03-24.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags project clause so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1997-05-22
 */
@Repository
public class ProjectClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectClause> MAPPER = (rs, row) -> {
        ProjectClause entity = new ProjectClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ProjectClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectClause> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectClause> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectClause> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectClause> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectClause> findByPriority(int priority) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ProjectClause> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectClause> findByCreatedBy(String createdBy) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectClause> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectClause> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ProjectClause> findByPriority2(int priority) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectClause> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectClause> findByProjectRef(String projectRef) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectClause> findByProjectRef2(String projectRef) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectClause> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectClause> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectClause> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectClause> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectClause> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectClause> findByClauseNo3(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ProjectClause> findByProjectRef3(String projectRef) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectClause> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectClause> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectClause> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, PROJECT_REF, GROSS_WEIGHT_KG, EXPIRY_DATE, CURRENCY_CODE FROM QNM.PROJECT_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
