/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerLimitRepository - generated from the policy administration domain model; maintained by hand since 2012-06-19.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles broker limit for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2001-09-07
 */
@Repository
public class BrokerLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerLimit> MAPPER = (rs, row) -> {
        BrokerLimit entity = new BrokerLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public BrokerLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerLimit> findByQuantity(int quantity) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLimit> findByVesselName(String vesselName) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByStatusCode(String statusCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerLimit> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerLimit> findByStatusCode2(String statusCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLimit> findByCargoClass(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerLimit> findByQuantity2(int quantity) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLimit> findByVesselName2(String vesselName) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByCountryCode2(String countryCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLimit> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerLimit> findByVesselName3(String vesselName) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerLimit> findByPriority(int priority) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerLimit> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerLimit> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByLimitNo5(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerLimit> findByCountryCode3(String countryCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLimit> findByLimitNo6(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByVesselName4(String vesselName) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerLimit> findByLimitNo7(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerLimit> findByCountryCode4(String countryCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLimit> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerLimit> findByPriority2(int priority) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerLimit> findByStatusCode3(String statusCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerLimit> findByQuantity3(int quantity) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLimit> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerLimit> findByStatusCode4(String statusCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerLimit> findByCountryCode5(String countryCode) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLimit> findByCargoClass6(String cargoClass) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerLimit> findByPriority3(int priority) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerLimit> findByLimitNo8(String limitNo) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<BrokerLimit> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LIMIT_NO, BROKER_REF, RESERVE_AMOUNT, RATE_PCT, TAX_AMOUNT FROM QNM.BROKER_LIMIT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
