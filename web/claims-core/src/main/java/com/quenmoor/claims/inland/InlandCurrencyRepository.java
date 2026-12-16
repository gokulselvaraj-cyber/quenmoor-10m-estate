/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2017-06-23.
 */
package com.quenmoor.claims.inland;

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
 * Component that re-rates inland currency for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2000-12-21
 */
@Repository
public class InlandCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCurrency> MAPPER = (rs, row) -> {
        InlandCurrency entity = new InlandCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public InlandCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCurrency> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCurrency> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCurrency> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCurrency> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByContactEmail(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findByInlandRef(String inlandRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCurrency> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCurrency> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandCurrency> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCurrency> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCurrency> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandCurrency> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCurrency> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByInlandRef2(String inlandRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCurrency> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCurrency> findByInlandRef3(String inlandRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCurrency> findByCurrencyNo5(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByContactEmail7(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByTaxAmount9(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByTaxAmount10(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandCurrency> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandCurrency> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandCurrency> findByCurrencyNo6(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<InlandCurrency> findByTaxAmount11(BigDecimal taxAmount) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCurrency> findByContactEmail8(String contactEmail) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCurrency> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandCurrency> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, INLAND_REF, EFFECTIVE_DATE, CURRENCY_CODE, RATE_PCT FROM QNM.INLAND_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
