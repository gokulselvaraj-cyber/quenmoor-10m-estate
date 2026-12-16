/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageReserveRepository - generated from the policy administration domain model; maintained by hand since 1994-02-15.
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
 * Component that reverses storage reserve so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2002-01-21
 */
@Repository
public class StorageReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageReserve> MAPPER = (rs, row) -> {
        StorageReserve entity = new StorageReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public StorageReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageReserve> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<StorageReserve> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageReserve> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<StorageReserve> findByQuantity(int quantity) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageReserve> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageReserve> findByInsuredName(String insuredName) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageReserve> findByQuantity2(int quantity) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageReserve> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageReserve> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageReserve> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageReserve> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageReserve> findByCargoClass(String cargoClass) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageReserve> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<StorageReserve> findByQuantity3(int quantity) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageReserve> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageReserve> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<StorageReserve> findByQuantity4(int quantity) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StorageReserve> findByRemarks(String remarks) {
        String sql = "SELECT RESERVE_NO, STORAGE_REF, SETTLEMENT_DATE, REMARKS, CURRENCY_CODE FROM QNM.STORAGE_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
