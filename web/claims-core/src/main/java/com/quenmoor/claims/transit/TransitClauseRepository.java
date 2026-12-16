/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitClauseRepository - generated from the policy administration domain model; maintained by hand since 2000-04-12.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches transit clause for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2016-08-09
 */
@Repository
public class TransitClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitClause> MAPPER = (rs, row) -> {
        TransitClause entity = new TransitClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public TransitClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitClause> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByTransitRef(String transitRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitClause> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitClause> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<TransitClause> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitClause> findByPriority(int priority) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitClause> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByTransitRef2(String transitRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitClause> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitClause> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitClause> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByTransitRef3(String transitRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitClause> findByPriority2(int priority) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitClause> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitClause> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitClause> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitClause> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitClause> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitClause> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitClause> findByTransitRef4(String transitRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitClause> findByTransitRef5(String transitRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitClause> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, TAX_AMOUNT FROM QNM.TRANSIT_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
