/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitConditionRepository - generated from the policy administration domain model; maintained by hand since 2025-08-20.
 */
package com.quenmoor.claims.transit;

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
 * Component that allocates transit condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1994-04-04
 */
@Repository
public class TransitConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCondition> MAPPER = (rs, row) -> {
        TransitCondition entity = new TransitCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public TransitConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCondition> findByTransitRef(String transitRef) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCondition> findByPriority(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCondition> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitCondition> findByStatusCode(String statusCode) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCondition> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitCondition> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByPriority2(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<TransitCondition> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCondition> findByCountryCode(String countryCode) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitCondition> findByCountryCode2(String countryCode) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitCondition> findByTransitRef2(String transitRef) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCondition> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCondition> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitCondition> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitCondition> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitCondition> findByStatusCode2(String statusCode) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitCondition> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitCondition> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByTransitRef3(String transitRef) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCondition> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<TransitCondition> findByPriority3(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCondition> findByTransitRef4(String transitRef) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCondition> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitCondition> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<TransitCondition> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByCreatedTs10(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<TransitCondition> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitCondition> findByPriority4(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCondition> findByConditionNo5(String conditionNo) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<TransitCondition> findByPriority5(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCondition> findByCreatedTs11(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCondition> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitCondition> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitCondition> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCondition> findByPriority6(int priority) {
        String sql = "SELECT CONDITION_NO, TRANSIT_REF, EXPIRY_DATE, PRIORITY, STATUS_CODE FROM QNM.TRANSIT_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
