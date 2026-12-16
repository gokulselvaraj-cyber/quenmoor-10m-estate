/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSlipRepository - generated from the policy administration domain model; maintained by hand since 2003-02-13.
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
 * Component that reconciles storage slip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2002-08-18
 */
@Repository
public class StorageSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageSlip> MAPPER = (rs, row) -> {
        StorageSlip entity = new StorageSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public StorageSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageSlip> findByStorageRef(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<StorageSlip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByStorageRef2(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByStatusCode(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByCreatedBy(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByStatusCode2(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByStorageRef3(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByStorageRef4(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByStatusCode3(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByStatusCode4(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findByStorageRef5(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByStorageRef6(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByStatusCode5(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageSlip> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByStatusCode6(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<StorageSlip> findByCreatedBy4(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findByStorageRef7(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByGrossWeightKg9(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByGrossWeightKg10(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageSlip> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<StorageSlip> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByCreatedBy5(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findByStorageRef8(String storageRef) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageSlip> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageSlip> findByStatusCode7(String statusCode) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageSlip> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByGrossWeightKg11(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageSlip> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageSlip> findByCreatedBy6(String createdBy) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageSlip> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageSlip> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<StorageSlip> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, STORAGE_REF, RESERVE_AMOUNT, UPDATED_TS, LIEN_FLAG FROM QNM.STORAGE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
