/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2002-10-13.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on cargo recovery so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2004-11-28
 */
@Repository
public class CargoRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoRecovery> MAPPER = (rs, row) -> {
        CargoRecovery entity = new CargoRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public CargoRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoRecovery> findByStatusCode(String statusCode) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoRecovery> findByCargoClass(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRecovery> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRecovery> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoRecovery> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRecovery> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<CargoRecovery> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoRecovery> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoRecovery> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoRecovery> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoRecovery> findByStatusCode2(String statusCode) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoRecovery> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRecovery> findByCargoRef(String cargoRef) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRecovery> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoRecovery> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoRecovery> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoRecovery> findByStatusCode3(String statusCode) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoRecovery> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRecovery> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoRecovery> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoRecovery> findByCargoRef2(String cargoRef) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoRecovery> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoRecovery> findByCargoClass4(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, CARGO_REF, TAX_AMOUNT, EXPIRY_DATE, STATUS_CODE FROM QNM.CARGO_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
