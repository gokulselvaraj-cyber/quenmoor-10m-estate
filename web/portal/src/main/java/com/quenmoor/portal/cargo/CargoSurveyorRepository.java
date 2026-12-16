/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2020-01-25.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts cargo surveyor for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-11-11
 */
@Repository
public class CargoSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoSurveyor> MAPPER = (rs, row) -> {
        CargoSurveyor entity = new CargoSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public CargoSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoSurveyor> findByCountryCode(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSurveyor> findByCountryCode2(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSurveyor> findByCargoClass(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSurveyor> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoSurveyor> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoSurveyor> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoSurveyor> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoSurveyor> findByCountryCode3(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSurveyor> findByVesselName(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoSurveyor> findByVesselName2(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<CargoSurveyor> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoSurveyor> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoSurveyor> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<CargoSurveyor> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoSurveyor> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<CargoSurveyor> findByCountryCode4(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSurveyor> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoSurveyor> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoSurveyor> findByCountryCode5(String countryCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSurveyor> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoSurveyor> findByInsuredName(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoSurveyor> findByPerilCode(String perilCode) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoSurveyor> findByVesselName3(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoSurveyor> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoSurveyor> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoSurveyor> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, CARGO_REF, TREATY_REF, CURRENCY_CODE, INSURED_NAME FROM QNM.CARGO_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
