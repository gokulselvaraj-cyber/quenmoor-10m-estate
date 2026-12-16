/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageAllocationRepository - generated from the policy administration domain model; maintained by hand since 1994-02-17.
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
 * Component that posts storage allocation for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-01-07
 */
@Repository
public class StorageAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageAllocation> MAPPER = (rs, row) -> {
        StorageAllocation entity = new StorageAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public StorageAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageAllocation> findByInsuredName(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageAllocation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAllocation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageAllocation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByStorageRef(String storageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAllocation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findByInsuredName2(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageAllocation> findByAllocationNo3(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAllocation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAllocation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageAllocation> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageAllocation> findByInsuredName3(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByInsuredName4(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByInsuredName5(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByAllocationNo4(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByInsuredName6(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageAllocation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAllocation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByAllocationNo5(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByInsuredName7(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageAllocation> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageAllocation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageAllocation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageAllocation> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findByInsuredName8(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByStorageRef2(String storageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAllocation> findByAllocationNo6(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageAllocation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageAllocation> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByAllocationNo7(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageAllocation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageAllocation> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<StorageAllocation> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageAllocation> findByInsuredName9(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<StorageAllocation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageAllocation> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findByAllocationNo8(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<StorageAllocation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageAllocation> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findByStorageRef3(String storageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAllocation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<StorageAllocation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<StorageAllocation> findByStorageRef4(String storageRef) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageAllocation> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageAllocation> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<StorageAllocation> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, STORAGE_REF, UPDATED_TS, GROSS_WEIGHT_KG, VOYAGE_REF FROM QNM.STORAGE_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
