/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageStatementRepository - generated from the policy administration domain model; maintained by hand since 2025-03-03.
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
 * Component that flags storage statement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2012-09-09
 */
@Repository
public class StorageStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageStatement> MAPPER = (rs, row) -> {
        StorageStatement entity = new StorageStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public StorageStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageStatement> findByStatusCode(String statusCode) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<StorageStatement> findByPriority(int priority) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageStatement> findByCreatedBy(String createdBy) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageStatement> findByInsuredName(String insuredName) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageStatement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageStatement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageStatement> findByPriority2(int priority) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageStatement> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageStatement> findByStatusCode2(String statusCode) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageStatement> findByStorageRef(String storageRef) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageStatement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageStatement> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageStatement> findByCreatedBy2(String createdBy) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageStatement> findByStatusCode3(String statusCode) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageStatement> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageStatement> findByInsuredName2(String insuredName) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageStatement> findByInsuredName3(String insuredName) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageStatement> findByPriority3(int priority) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageStatement> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<StorageStatement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageStatement> findByStatusCode4(String statusCode) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<StorageStatement> findByInsuredName4(String insuredName) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<StorageStatement> findByCreatedBy3(String createdBy) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageStatement> findByCreatedBy4(String createdBy) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<StorageStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<StorageStatement> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, STORAGE_REF, UPDATED_TS, SETTLEMENT_DATE, SUM_INSURED FROM QNM.STORAGE_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
