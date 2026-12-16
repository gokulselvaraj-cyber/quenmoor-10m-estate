/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRateRepository - generated from the policy administration domain model; maintained by hand since 2003-11-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles transit rate after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-10-27
 */
@Repository
public class TransitRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitRate> MAPPER = (rs, row) -> {
        TransitRate entity = new TransitRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public TransitRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitRate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<TransitRate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitRate> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitRate> findByCountryCode(String countryCode) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRate> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRate> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findByTransitRef(String transitRef) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRate> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitRate> findByTransitRef2(String transitRef) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRate> findByCountryCode2(String countryCode) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRate> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<TransitRate> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<TransitRate> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitRate> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findByLineCount(int lineCount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRate> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<TransitRate> findByLineCount2(int lineCount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRate> findByRateNo5(String rateNo) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<TransitRate> findByLineCount3(int lineCount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRate> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitRate> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByCountryCode3(String countryCode) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRate> findByCountryCode4(String countryCode) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRate> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitRate> findByTransitRef3(String transitRef) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRate> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRate> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRate> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRate> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRate> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitRate> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitRate> findByTransitRef4(String transitRef) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRate> findByEffectiveDate10(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, TRANSIT_REF, TAX_AMOUNT, RESERVE_AMOUNT, SUM_INSURED FROM QNM.TRANSIT_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
