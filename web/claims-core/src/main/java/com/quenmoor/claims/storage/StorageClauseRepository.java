/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageClauseRepository - generated from the policy administration domain model; maintained by hand since 2021-10-02.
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
 * Component that reports on storage clause when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2025-09-12
 */
@Repository
public class StorageClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageClause> MAPPER = (rs, row) -> {
        StorageClause entity = new StorageClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public StorageClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageClause> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageClause> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageClause> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClause> findByInsuredName(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<StorageClause> findByInsuredName2(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClause> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageClause> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClause> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClause> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClause> findByStorageRef(String storageRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClause> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClause> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<StorageClause> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClause> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageClause> findByInsuredName3(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<StorageClause> findByPriority(int priority) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageClause> findByInsuredName4(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageClause> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findByStorageRef2(String storageRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageClause> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageClause> findByPriority2(int priority) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<StorageClause> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findByPriority3(int priority) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageClause> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageClause> findByInsuredName5(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageClause> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageClause> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClause> findByClauseNo3(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<StorageClause> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClause> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageClause> findByPriority4(int priority) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageClause> findByInsuredName6(String insuredName) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageClause> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageClause> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageClause> findByClauseNo4(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<StorageClause> findByPriority5(int priority) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<StorageClause> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CLAUSE_NO, STORAGE_REF, GROSS_WEIGHT_KG, QUANTITY, INSURED_NAME FROM QNM.STORAGE_CLAUSE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
