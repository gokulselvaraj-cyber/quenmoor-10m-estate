/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCoverageRepository - generated from the policy administration domain model; maintained by hand since 2008-03-19.
 */
package com.quenmoor.claims.hull;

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
 * Component that loads hull coverage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2001-07-19
 */
@Repository
public class HullCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCoverage> MAPPER = (rs, row) -> {
        HullCoverage entity = new HullCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public HullCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findByLineCount(int lineCount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCoverage> findByCountryCode(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByCoverageNo2(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCoverage> findByCountryCode2(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCoverage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCoverage> findByPerilCode(String perilCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullCoverage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByPerilCode2(String perilCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullCoverage> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByCountryCode3(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByPerilCode3(String perilCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullCoverage> findByCoverageNo3(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findByCountryCode4(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCoverage> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCoverage> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByCountryCode5(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByCoverageNo4(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCoverage> findByLineCount2(int lineCount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCoverage> findByPerilCode4(String perilCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullCoverage> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByCountryCode6(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCoverage> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByLineCount3(int lineCount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCoverage> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCoverage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCoverage> findByCountryCode7(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCoverage> findByCoverageNo5(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findByCountryCode8(String countryCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullCoverage> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCoverage> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullCoverage> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCoverage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCoverage> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullCoverage> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCoverage> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findByHullRef(String hullRef) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCoverage> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCoverage> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullCoverage> findByHullRef2(String hullRef) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCoverage> findByCoverageNo6(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<HullCoverage> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT COVERAGE_NO, HULL_REF, CREATED_TS, LINE_COUNT, COUNTRY_CODE FROM QNM.HULL_COVERAGE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
