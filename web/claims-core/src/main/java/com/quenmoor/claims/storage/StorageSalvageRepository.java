/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSalvageRepository - generated from the policy administration domain model; maintained by hand since 2002-11-21.
 */
package com.quenmoor.claims.storage;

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
 * Component that re-rates storage salvage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2005-07-01
 */
@Repository
public class StorageSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageSalvage> MAPPER = (rs, row) -> {
        StorageSalvage entity = new StorageSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public StorageSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageSalvage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSalvage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSalvage> findByContactEmail(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageSalvage> findByStorageRef(String storageRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSalvage> findByStorageRef2(String storageRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSalvage> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageSalvage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageSalvage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<StorageSalvage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageSalvage> findByStorageRef3(String storageRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSalvage> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageSalvage> findByCargoClass(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageSalvage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<StorageSalvage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageSalvage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageSalvage> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<StorageSalvage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageSalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<StorageSalvage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageSalvage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageSalvage> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageSalvage> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageSalvage> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<StorageSalvage> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageSalvage> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageSalvage> findByStorageRef4(String storageRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSalvage> findByStorageRef5(String storageRef) {
        String sql = "SELECT SALVAGE_NO, STORAGE_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_SALVAGE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

}
