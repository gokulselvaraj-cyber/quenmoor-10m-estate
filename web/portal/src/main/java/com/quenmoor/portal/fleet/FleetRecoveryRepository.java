/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRecoveryRepository - generated from the policy administration domain model; maintained by hand since 1999-12-13.
 */
package com.quenmoor.portal.fleet;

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
 * Component that approves fleet recovery for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1999-07-24
 */
@Repository
public class FleetRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetRecovery> MAPPER = (rs, row) -> {
        FleetRecovery entity = new FleetRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public FleetRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<FleetRecovery> findByLineCount(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByLineCount2(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetRecovery> findByLineCount3(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByInsuredName(String insuredName) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRecovery> findByLineCount4(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetRecovery> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetRecovery> findByLineCount5(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetRecovery> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRecovery> findByFleetRef(String fleetRef) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRecovery> findByFleetRef2(String fleetRef) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRecovery> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRecovery> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findByCountryCode(String countryCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetRecovery> findByLineCount6(int lineCount) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetRecovery> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<FleetRecovery> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRecovery> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRecovery> findByCountryCode2(String countryCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetRecovery> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRecovery> findByQuantity(int quantity) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetRecovery> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRecovery> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRecovery> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRecovery> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetRecovery> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT RECOVERY_NO, FLEET_REF, LINE_COUNT, CREATED_TS, RATE_PCT FROM QNM.FLEET_RECOVERY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
