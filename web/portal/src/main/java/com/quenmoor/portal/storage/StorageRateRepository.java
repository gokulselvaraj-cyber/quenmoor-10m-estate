/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRateRepository - generated from the policy administration domain model; maintained by hand since 2009-04-28.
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
 * Component that flags storage rate after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-05-23
 */
@Repository
public class StorageRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageRate> MAPPER = (rs, row) -> {
        StorageRate entity = new StorageRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public StorageRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageRate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageRate> findByQuantity(int quantity) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageRate> findByPriority(int priority) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageRate> findByQuantity2(int quantity) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageRate> findByQuantity3(int quantity) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageRate> findByPriority2(int priority) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageRate> findByStorageRef(String storageRef) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRate> findByVesselName(String vesselName) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageRate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<StorageRate> findByStatusCode(String statusCode) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageRate> findByContactEmail(String contactEmail) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageRate> findByStorageRef2(String storageRef) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageRate> findByPriority3(int priority) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, STORAGE_REF, QUANTITY, STATUS_CODE, APPROVED_FLAG FROM QNM.STORAGE_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

}
