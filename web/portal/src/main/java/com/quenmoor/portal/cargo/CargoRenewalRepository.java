/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRenewalRepository - generated from the policy administration domain model; maintained by hand since 2024-09-22.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts cargo renewal when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2021-10-21
 */
@Repository
public class CargoRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoRenewal> MAPPER = (rs, row) -> {
        CargoRenewal entity = new CargoRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public CargoRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoRenewal> findByPerilCode(String perilCode) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoRenewal> findByCargoRef(String cargoRef) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRenewal> findByCargoClass(String cargoClass) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRenewal> findByLineCount(int lineCount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoRenewal> findByLineCount2(int lineCount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoRenewal> findByInsuredName(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByPerilCode2(String perilCode) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoRenewal> findByInsuredName2(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByInsuredName3(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByInsuredName4(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRenewal> findByPerilCode3(String perilCode) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoRenewal> findByInsuredName5(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRenewal> findByPerilCode4(String perilCode) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoRenewal> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoRenewal> findByInsuredName6(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByContainerCount(int containerCount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoRenewal> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRenewal> findByRenewalNo2(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByRenewalNo3(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByPerilCode5(String perilCode) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoRenewal> findByCargoRef2(String cargoRef) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRenewal> findByRenewalNo4(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByRenewalNo5(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByInsuredName7(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByContainerCount2(int containerCount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoRenewal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoRenewal> findByRenewalNo6(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByRenewalNo7(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<CargoRenewal> findByLineCount3(int lineCount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoRenewal> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRenewal> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoRenewal> findByInsuredName8(String insuredName) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoRenewal> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoRenewal> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoRenewal> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRenewal> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RENEWAL_NO, CARGO_REF, SURVEYOR_REF, LINE_COUNT, GROSS_AMOUNT FROM QNM.CARGO_RENEWAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
