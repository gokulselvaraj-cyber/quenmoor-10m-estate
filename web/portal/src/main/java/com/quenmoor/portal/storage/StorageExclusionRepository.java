/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageExclusionRepository - generated from the policy administration domain model; maintained by hand since 2005-03-20.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates storage exclusion for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-05-11
 */
@Repository
public class StorageExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageExclusion> MAPPER = (rs, row) -> {
        StorageExclusion entity = new StorageExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public StorageExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageExclusion> findByStorageRef(String storageRef) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExclusion> findByStorageRef2(String storageRef) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExclusion> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageExclusion> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageExclusion> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageExclusion> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageExclusion> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageExclusion> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByStorageRef3(String storageRef) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExclusion> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageExclusion> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageExclusion> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<StorageExclusion> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<StorageExclusion> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByVesselName(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageExclusion> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageExclusion> findByPriority(int priority) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<StorageExclusion> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageExclusion> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByQuantity(int quantity) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageExclusion> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageExclusion> findByStorageRef4(String storageRef) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExclusion> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByVesselName3(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageExclusion> findByQuantity2(int quantity) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageExclusion> findByStorageRef5(String storageRef) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageExclusion> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageExclusion> findByVesselName4(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageExclusion> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageExclusion> findByPriority2(int priority) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageExclusion> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, STORAGE_REF, VESSEL_NAME, EXPIRY_DATE, QUANTITY FROM QNM.STORAGE_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
