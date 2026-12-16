/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCancellationRepository - generated from the policy administration domain model; maintained by hand since 2015-11-18.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates cargo cancellation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2017-01-19
 */
@Repository
public class CargoCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCancellation> MAPPER = (rs, row) -> {
        CargoCancellation entity = new CargoCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public CargoCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCancellation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoCancellation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByQuantity(int quantity) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCancellation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCancellation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCancellation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCancellation> findByCargoRef(String cargoRef) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCancellation> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCancellation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCancellation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByPriority(int priority) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCancellation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCancellation> findByCountryCode(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCancellation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCancellation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCancellation> findByCountryCode2(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCancellation> findByCancellationNo6(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByCountryCode3(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCancellation> findByCancellationNo7(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCancellation> findByCountryCode4(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCancellation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCancellation> findByPriority2(int priority) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCancellation> findByPriority3(int priority) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCancellation> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCancellation> findByCancellationNo8(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<CargoCancellation> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoCancellation> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCancellation> findByCountryCode5(String countryCode) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCancellation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, CARGO_REF, SURVEYOR_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.CARGO_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
