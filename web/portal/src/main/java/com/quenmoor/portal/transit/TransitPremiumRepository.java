/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPremiumRepository - generated from the policy administration domain model; maintained by hand since 2020-08-25.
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
 * Component that enriches transit premium when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1998-08-26
 */
@Repository
public class TransitPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitPremium> MAPPER = (rs, row) -> {
        TransitPremium entity = new TransitPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public TransitPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitPremium> findByTransitRef(String transitRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPremium> findByPriority(int priority) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPremium> findByLineCount(int lineCount) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitPremium> findByTransitRef2(String transitRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPremium> findByStatusCode(String statusCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPremium> findByCountryCode(String countryCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPremium> findByLineCount2(int lineCount) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitPremium> findByStatusCode2(String statusCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPremium> findByPriority2(int priority) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<TransitPremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<TransitPremium> findByLineCount3(int lineCount) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitPremium> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPremium> findByTransitRef3(String transitRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPremium> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPremium> findByStatusCode3(String statusCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPremium> findByPriority3(int priority) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPremium> findByStatusCode4(String statusCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPremium> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPremium> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPremium> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPremium> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPremium> findByTransitRef4(String transitRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPremium> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPremium> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<TransitPremium> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findByCountryCode2(String countryCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPremium> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitPremium> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPremium> findByPremiumNo4(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<TransitPremium> findByCountryCode3(String countryCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPremium> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findByCreatedBy5(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findByCreatedBy6(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPremium> findByCreatedBy7(String createdBy) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPremium> findByStatusCode5(String statusCode) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPremium> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, TRANSIT_REF, COUNTRY_CODE, CREATED_BY, SUM_INSURED FROM QNM.TRANSIT_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
