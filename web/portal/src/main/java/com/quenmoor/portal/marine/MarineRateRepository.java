/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRateRepository - generated from the policy administration domain model; maintained by hand since 2000-09-23.
 */
package com.quenmoor.portal.marine;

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
 * Component that posts marine rate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1997-05-14
 */
@Repository
public class MarineRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineRate> MAPPER = (rs, row) -> {
        MarineRate entity = new MarineRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public MarineRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineRate> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineRate> findByMarineRef(String marineRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRate> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRate> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineRate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRate> findByMarineRef2(String marineRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineRate> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRate> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineRate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineRate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRate> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineRate> findByMarineRef3(String marineRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRate> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineRate> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineRate> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByMarineRef4(String marineRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRate> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineRate> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineRate> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineRate> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineRate> findByRateNo5(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findByRateNo6(String rateNo) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<MarineRate> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineRate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineRate> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, MARINE_REF, EXPIRY_DATE, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.MARINE_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
