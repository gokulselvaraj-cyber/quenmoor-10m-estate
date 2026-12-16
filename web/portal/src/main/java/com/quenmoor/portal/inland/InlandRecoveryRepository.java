/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2012-05-04.
 */
package com.quenmoor.portal.inland;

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
 * Component that reconciles inland recovery once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2012-12-27
 */
@Repository
public class InlandRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandRecovery> MAPPER = (rs, row) -> {
        InlandRecovery entity = new InlandRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public InlandRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandRecovery> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByInlandRef(String inlandRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRecovery> findByInlandRef2(String inlandRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRecovery> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRecovery> findByRemarks(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRecovery> findByContactEmail(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandRecovery> findByRemarks2(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandRecovery> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandRecovery> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRecovery> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandRecovery> findByRemarks3(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRecovery> findByInlandRef3(String inlandRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByInlandRef4(String inlandRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRecovery> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByRecoveryNo4(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandRecovery> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandRecovery> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRecovery> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByRecoveryNo5(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByCountryCode(String countryCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRecovery> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRecovery> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandRecovery> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandRecovery> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandRecovery> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRecovery> findByRemarks4(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandRecovery> findByCountryCode2(String countryCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRecovery> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandRecovery> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByCountryCode3(String countryCode) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandRecovery> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRecovery> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandRecovery> findByRecoveryNo6(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRecovery> findByRecoveryNo7(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<InlandRecovery> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandRecovery> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandRecovery> findByRemarks5(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandRecovery> findByRemarks6(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandRecovery> findByInlandRef5(String inlandRef) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandRecovery> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandRecovery> findByRemarks7(String remarks) {
        String sql = "SELECT RECOVERY_NO, INLAND_REF, CURRENCY_CODE, COUNTRY_CODE, UPDATED_TS FROM QNM.INLAND_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
