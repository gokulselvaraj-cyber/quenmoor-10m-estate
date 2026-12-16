/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2021-11-26.
 */
package com.quenmoor.portal.storage;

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
 * Component that extracts storage reconciliation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-06-03
 */
@Repository
public class StorageReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageReconciliation> MAPPER = (rs, row) -> {
        StorageReconciliation entity = new StorageReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public StorageReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageReconciliation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageReconciliation> findByStorageRef(String storageRef) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageReconciliation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageReconciliation> findByCountryCode(String countryCode) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageReconciliation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageReconciliation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageReconciliation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageReconciliation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageReconciliation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageReconciliation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageReconciliation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageReconciliation> findByPriority(int priority) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageReconciliation> findByStorageRef2(String storageRef) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<StorageReconciliation> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, STORAGE_REF, COUNTRY_CODE, QUANTITY, GROSS_AMOUNT FROM QNM.STORAGE_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
