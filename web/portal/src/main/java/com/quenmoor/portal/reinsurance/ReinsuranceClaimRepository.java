/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceClaimRepository - generated from the policy administration domain model; maintained by hand since 2021-07-28.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance claim before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-09-21
 */
@Repository
public class ReinsuranceClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceClaim> MAPPER = (rs, row) -> {
        ReinsuranceClaim entity = new ReinsuranceClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public ReinsuranceClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceClaim> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findByCargoClass(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceClaim> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ReinsuranceClaim> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClaim> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceClaim> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findByGrossWeightKg8(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceClaim> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ReinsuranceClaim> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceClaim> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ReinsuranceClaim> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClaim> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceClaim> findByClaimNo4(String claimNo) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ReinsuranceClaim> findByClaimNo5(String claimNo) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ReinsuranceClaim> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceClaim> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceClaim> findByCargoClass7(String cargoClass) {
        String sql = "SELECT CLAIM_NO, REINSURANCE_REF, EXPIRY_DATE, CARGO_CLASS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CLAIM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
