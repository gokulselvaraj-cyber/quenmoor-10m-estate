/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2005-06-14.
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
 * Component that reports on storage recovery for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2019-07-11
 */
@Repository
public class StorageRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageRecovery> MAPPER = (rs, row) -> {
        StorageRecovery entity = new StorageRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public StorageRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageRecovery> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRecovery> findByStorageRef(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageRecovery> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageRecovery> findByContainerCount(int containerCount) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<StorageRecovery> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRecovery> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageRecovery> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageRecovery> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageRecovery> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRecovery> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageRecovery> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageRecovery> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageRecovery> findByStorageRef2(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRecovery> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageRecovery> findByStorageRef3(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRecovery> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageRecovery> findByStorageRef4(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<StorageRecovery> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRecovery> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageRecovery> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageRecovery> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageRecovery> findByStorageRef5(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByStorageRef6(String storageRef) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRecovery> findByCountryCode(String countryCode) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, STORAGE_REF, TREATY_REF, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.STORAGE_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

}
