/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2007-12-01.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates broker recovery when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2022-12-23
 */
@Repository
public class BrokerRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerRecovery> MAPPER = (rs, row) -> {
        BrokerRecovery entity = new BrokerRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public BrokerRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findByRemarks(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRecovery> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRecovery> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findByRemarks2(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRecovery> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByRecoveryNo4(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRecovery> findByRemarks3(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByRemarks4(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findByRemarks5(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findByRemarks6(String remarks) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerRecovery> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRecovery> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByRecoveryNo5(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRecovery> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRecovery> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerRecovery> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRecovery> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerRecovery> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerRecovery> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerRecovery> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerRecovery> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRecovery> findByRecoveryNo6(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<BrokerRecovery> findByRecoveryNo7(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, BROKER_REF, RATE_PCT, SURVEYOR_REF, EFFECTIVE_DATE FROM QNM.BROKER_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

}
