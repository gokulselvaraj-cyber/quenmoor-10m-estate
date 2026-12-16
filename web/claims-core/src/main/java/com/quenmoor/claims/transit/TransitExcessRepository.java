/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitExcessRepository - generated from the policy administration domain model; maintained by hand since 2011-10-11.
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
 * Component that re-rates transit excess ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1996-11-08
 */
@Repository
public class TransitExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitExcess> MAPPER = (rs, row) -> {
        TransitExcess entity = new TransitExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public TransitExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitExcess> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<TransitExcess> findByTransitRef(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findByTransitRef2(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<TransitExcess> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitExcess> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<TransitExcess> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitExcess> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitExcess> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitExcess> findByTransitRef3(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExcess> findByTransitRef4(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExcess> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExcess> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitExcess> findByCountryCode(String countryCode) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitExcess> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitExcess> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<TransitExcess> findByTransitRef5(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitExcess> findByCountryCode2(String countryCode) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitExcess> findByInsuredName6(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByInsuredName7(String insuredName) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitExcess> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitExcess> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitExcess> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitExcess> findByTransitRef6(String transitRef) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitExcess> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitExcess> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExcess> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, TRANSIT_REF, INSURED_NAME, APPROVED_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
