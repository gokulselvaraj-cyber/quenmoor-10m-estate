/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceHoldRepository - generated from the policy administration domain model; maintained by hand since 2010-01-15.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses reinsurance hold when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1999-02-14
 */
@Repository
public class ReinsuranceHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceHold> MAPPER = (rs, row) -> {
        ReinsuranceHold entity = new ReinsuranceHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public ReinsuranceHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceHold> findByCargoClass(String cargoClass) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceHold> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceHold> findByPriority(int priority) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceHold> findByStatusCode(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceHold> findByCargoClass2(String cargoClass) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceHold> findByStatusCode2(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceHold> findByPriority2(int priority) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceHold> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceHold> findByStatusCode3(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceHold> findByCountryCode(String countryCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceHold> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceHold> findByStatusCode4(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceHold> findByCountryCode2(String countryCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceHold> findByCountryCode3(String countryCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceHold> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceHold> findByBrokerRef(String brokerRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceHold> findByCargoClass3(String cargoClass) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceHold> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceHold> findByCountryCode4(String countryCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceHold> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceHold> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceHold> findByCountryCode5(String countryCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceHold> findByCargoClass4(String cargoClass) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceHold> findByCargoClass5(String cargoClass) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceHold> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceHold> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceHold> findByStatusCode5(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<ReinsuranceHold> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceHold> findByStatusCode6(String statusCode) {
        String sql = "SELECT HOLD_NO, REINSURANCE_REF, CARGO_CLASS, COUNTRY_CODE, GROSS_AMOUNT FROM QNM.REINSURANCE_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
