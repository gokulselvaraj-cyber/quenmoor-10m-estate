/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCessionRepository - generated from the policy administration domain model; maintained by hand since 2023-09-18.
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
 * Component that extracts storage cession for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2011-03-21
 */
@Repository
public class StorageCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageCession> MAPPER = (rs, row) -> {
        StorageCession entity = new StorageCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public StorageCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageCession> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCession> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByStatusCode(String statusCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCession> findByStorageRef(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageCession> findByStorageRef2(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByStatusCode2(String statusCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCession> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageCession> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByStatusCode3(String statusCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageCession> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCession> findByStorageRef3(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByStatusCode4(String statusCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCession> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCession> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageCession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByStorageRef4(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageCession> findByStorageRef5(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByStorageRef6(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCession> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByStorageRef7(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByStorageRef8(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByStorageRef9(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCession> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByStorageRef10(String storageRef) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageCession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<StorageCession> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCession> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageCession> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageCession> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageCession> findByStatusCode5(String statusCode) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageCession> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageCession> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<StorageCession> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageCession> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CESSION_NO, STORAGE_REF, APPROVED_FLAG, RESERVE_AMOUNT, CURRENCY_CODE FROM QNM.STORAGE_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
