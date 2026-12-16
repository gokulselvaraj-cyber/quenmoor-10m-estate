/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePerilRepository - generated from the policy administration domain model; maintained by hand since 2024-08-09.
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
 * Component that extracts storage peril for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1998-04-26
 */
@Repository
public class StoragePerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StoragePeril> MAPPER = (rs, row) -> {
        StoragePeril entity = new StoragePeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public StoragePerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StoragePeril> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<StoragePeril> findByRemarks(String remarks) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePeril> findByLineCount(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByLineCount2(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByStatusCode(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByStorageRef(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByStatusCode2(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByStorageRef2(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StoragePeril> findByRemarks2(String remarks) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePeril> findByQuantity(int quantity) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePeril> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StoragePeril> findByStorageRef3(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByLineCount3(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<StoragePeril> findByStatusCode3(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByQuantity2(int quantity) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<StoragePeril> findByStorageRef4(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByLineCount4(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByRemarks3(String remarks) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePeril> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StoragePeril> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByStatusCode4(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByStatusCode5(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePeril> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByRemarks4(String remarks) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePeril> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findByStatusCode6(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByLineCount5(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StoragePeril> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<StoragePeril> findByLineCount6(int lineCount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<StoragePeril> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePeril> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePeril> findByStorageRef5(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByQuantity3(int quantity) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePeril> findByQuantity4(int quantity) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePeril> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StoragePeril> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByStorageRef6(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StoragePeril> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StoragePeril> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StoragePeril> findByStatusCode7(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StoragePeril> findByRemarks5(String remarks) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StoragePeril> findByStatusCode8(String statusCode) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StoragePeril> findByStorageRef7(String storageRef) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StoragePeril> findByQuantity5(int quantity) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<StoragePeril> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, STORAGE_REF, NET_AMOUNT, TAX_AMOUNT, QUANTITY FROM QNM.STORAGE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
