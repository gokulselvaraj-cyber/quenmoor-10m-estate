/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2003-06-23.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates project deductible after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2017-08-15
 */
@Repository
public class ProjectDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectDeductible> MAPPER = (rs, row) -> {
        ProjectDeductible entity = new ProjectDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public ProjectDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectDeductible> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectDeductible> findByQuantity(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectDeductible> findByVesselName(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectDeductible> findByCountryCode(String countryCode) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectDeductible> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectDeductible> findByPriority(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectDeductible> findByLineCount(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectDeductible> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectDeductible> findByVesselName2(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectDeductible> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectDeductible> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectDeductible> findByPerilCode(String perilCode) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, PROJECT_REF, BROKER_REF, GROSS_AMOUNT, VESSEL_NAME FROM QNM.PROJECT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

}
