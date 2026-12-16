/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSurveyorRepository - generated from the policy administration domain model; maintained by hand since 1999-05-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit surveyor when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2000-02-22
 */
@Repository
public class TransitSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitSurveyor> MAPPER = (rs, row) -> {
        TransitSurveyor entity = new TransitSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public TransitSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitSurveyor> findByLineCount(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitSurveyor> findByLineCount2(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSurveyor> findByLineCount3(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findBySurveyorNo4(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByCountryCode(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSurveyor> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByLineCount4(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findByTransitRef(String transitRef) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSurveyor> findByPerilCode(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByTransitRef2(String transitRef) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSurveyor> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSurveyor> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByTransitRef3(String transitRef) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSurveyor> findBySurveyorNo5(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByPerilCode2(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findBySurveyorNo6(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSurveyor> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSurveyor> findByPerilCode3(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitSurveyor> findByPerilCode4(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSurveyor> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSurveyor> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitSurveyor> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSurveyor> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByTransitRef4(String transitRef) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSurveyor> findBySurveyorNo7(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitSurveyor> findByLineCount5(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findBySurveyorNo8(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<TransitSurveyor> findByCountryCode2(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSurveyor> findByCountryCode3(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSurveyor> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitSurveyor> findByPerilCode5(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByPerilCode6(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitSurveyor> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitSurveyor> findByCountryCode4(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitSurveyor> findByLineCount6(int lineCount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitSurveyor> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, TRANSIT_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, GROSS_AMOUNT FROM QNM.TRANSIT_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
