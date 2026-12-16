/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPerilRepository - generated from the policy administration domain model; maintained by hand since 1999-07-07.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches inland peril for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-01-18
 */
@Repository
public class InlandPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandPeril> MAPPER = (rs, row) -> {
        InlandPeril entity = new InlandPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public InlandPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByQuantity(int quantity) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPeril> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPeril> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByVesselName(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByContainerCount(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByContainerCount2(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByCargoClass(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByInlandRef(String inlandRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPeril> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandPeril> findByContainerCount3(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandPeril> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByInlandRef2(String inlandRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByQuantity2(int quantity) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPeril> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByVesselName2(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandPeril> findByQuantity3(int quantity) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPeril> findByVesselName3(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPeril> findByVesselName4(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPeril> findByVesselName5(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByContainerCount4(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandPeril> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByInlandRef3(String inlandRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPeril> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPeril> findByPerilNo5(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByCargoClass6(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByVesselName6(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByPerilNo6(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByCargoClass7(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByInlandRef4(String inlandRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPeril> findByContainerCount5(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByCargoClass8(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByVesselName7(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByPerilNo7(String perilNo) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<InlandPeril> findByContainerCount6(int containerCount) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPeril> findByVesselName8(String vesselName) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandPeril> findByQuantity4(int quantity) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPeril> findByCargoClass9(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByQuantity5(int quantity) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandPeril> findByCargoClass10(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandPeril> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPeril> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandPeril> findByCargoClass11(String cargoClass) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandPeril> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, INLAND_REF, EXPIRY_DATE, CONTAINER_COUNT, VESSEL_NAME FROM QNM.INLAND_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
