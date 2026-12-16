/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectQuoteRepository - generated from the policy administration domain model; maintained by hand since 1997-09-17.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts project quote when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1999-04-11
 */
@Repository
public class ProjectQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectQuote> MAPPER = (rs, row) -> {
        ProjectQuote entity = new ProjectQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public ProjectQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectQuote> findByCreatedBy(String createdBy) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectQuote> findByQuantity(int quantity) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectQuote> findByQuantity2(int quantity) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectQuote> findByCargoClass(String cargoClass) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectQuote> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectQuote> findByCargoClass2(String cargoClass) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectQuote> findByProjectRef(String projectRef) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectQuote> findByPriority(int priority) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectQuote> findByVesselName(String vesselName) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectQuote> findByProjectRef2(String projectRef) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectQuote> findByCreatedBy2(String createdBy) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectQuote> findByCreatedBy3(String createdBy) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectQuote> findByVesselName2(String vesselName) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectQuote> findByRemarks(String remarks) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<ProjectQuote> findByRemarks2(String remarks) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectQuote> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectQuote> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectQuote> findByPriority2(int priority) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectQuote> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectQuote> findByQuantity3(int quantity) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectQuote> findByCreatedBy4(String createdBy) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectQuote> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectQuote> findByProjectRef3(String projectRef) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectQuote> findByRemarks3(String remarks) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectQuote> findByCreatedBy5(String createdBy) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<ProjectQuote> findByCargoClass3(String cargoClass) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectQuote> findByVesselName3(String vesselName) {
        String sql = "SELECT QUOTE_NO, PROJECT_REF, TAX_AMOUNT, VESSEL_NAME, CARGO_CLASS FROM QNM.PROJECT_QUOTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
