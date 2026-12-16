/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCancellationRepository - generated from the policy administration domain model; maintained by hand since 2009-06-15.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves storage cancellation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2021-01-14
 */
@Repository
public class StorageCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCancellation> MAPPER = (rs, row) -> {
        StorageCancellation entity = new StorageCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public StorageCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByQuantity(int quantity) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCancellation> findByPriority(int priority) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageCancellation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageCancellation> findByVesselName(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCancellation> findByCreatedBy(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageCancellation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByContactEmail(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCancellation> findByStorageRef(String storageRef) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCancellation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByQuantity2(int quantity) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCancellation> findByPerilCode(String perilCode) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCancellation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByPerilCode2(String perilCode) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCancellation> findByStorageRef2(String storageRef) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCancellation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCancellation> findByQuantity3(int quantity) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCancellation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCancellation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageCancellation> findByVesselName2(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCancellation> findByQuantity4(int quantity) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCancellation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageCancellation> findByVesselName3(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCancellation> findByQuantity5(int quantity) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageCancellation> findByVesselName4(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCancellation> findByCancellationNo6(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<StorageCancellation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<StorageCancellation> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageCancellation> findByStorageRef3(String storageRef) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCancellation> findByPerilCode3(String perilCode) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageCancellation> findByVesselName5(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageCancellation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCancellation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCancellation> findByVesselName6(String vesselName) {
        String sql = "SELECT CANCELLATION_NO, STORAGE_REF, PRIORITY, TAX_AMOUNT, VESSEL_NAME FROM QNM.STORAGE_CANCELLATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
