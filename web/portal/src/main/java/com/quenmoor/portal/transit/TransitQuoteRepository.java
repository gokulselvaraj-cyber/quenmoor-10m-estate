/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitQuoteRepository - generated from the policy administration domain model; maintained by hand since 2020-11-03.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit quote so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-08-01
 */
@Repository
public class TransitQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitQuote> MAPPER = (rs, row) -> {
        TransitQuote entity = new TransitQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public TransitQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitQuote> findByCountryCode(String countryCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<TransitQuote> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitQuote> findByCountryCode2(String countryCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitQuote> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitQuote> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitQuote> findByTransitRef(String transitRef) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitQuote> findByStatusCode(String statusCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitQuote> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitQuote> findByPerilCode(String perilCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitQuote> findByPerilCode2(String perilCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitQuote> findByPriority(int priority) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitQuote> findByPerilCode3(String perilCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<TransitQuote> findByPerilCode4(String perilCode) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitQuote> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitQuote> findByTransitRef2(String transitRef) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<TransitQuote> findByPriority2(int priority) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitQuote> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, TRANSIT_REF, CREATED_TS, STATUS_CODE, PERIL_CODE FROM QNM.TRANSIT_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
