/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInsuredRepository - generated from the policy administration domain model; maintained by hand since 2005-07-18.
 */
package com.quenmoor.claims.cargo;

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
 * Component that allocates cargo insured so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2003-11-05
 */
@Repository
public class CargoInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoInsured> MAPPER = (rs, row) -> {
        CargoInsured entity = new CargoInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public CargoInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoInsured> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<CargoInsured> findByVesselName(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByCargoRef(String cargoRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInsured> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findByVesselName2(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByVesselName3(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByVesselName4(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByVesselName5(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInsured> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoInsured> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInsured> findByVesselName6(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByVesselName7(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInsured> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoInsured> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoInsured> findByVesselName8(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findByCountryCode(String countryCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoInsured> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoInsured> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoInsured> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoInsured> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByCargoRef2(String cargoRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInsured> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInsured> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoInsured> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoInsured> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoInsured> findByVesselName9(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByVesselName10(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByCountryCode4(String countryCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoInsured> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoInsured> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByCargoRef3(String cargoRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInsured> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoInsured> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByVesselName11(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<CargoInsured> findByInsuredNo3(String insuredNo) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<CargoInsured> findByCargoRef4(String cargoRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInsured> findByInsuredNo4(String insuredNo) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<CargoInsured> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoInsured> findByCargoRef5(String cargoRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInsured> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoInsured> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoInsured> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoInsured> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByCurrencyCode10(String currencyCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoInsured> findByVesselName12(String vesselName) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoInsured> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoInsured> findByCountryCode5(String countryCode) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoInsured> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoInsured> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, CARGO_REF, UPDATED_TS, COUNTRY_CODE, VESSEL_NAME FROM QNM.CARGO_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
