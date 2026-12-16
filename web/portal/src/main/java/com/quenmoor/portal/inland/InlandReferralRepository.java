/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReferralRepository - generated from the policy administration domain model; maintained by hand since 2007-04-16.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates inland referral for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2020-08-22
 */
@Repository
public class InlandReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandReferral> MAPPER = (rs, row) -> {
        InlandReferral entity = new InlandReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public InlandReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandReferral> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReferral> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandReferral> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReferral> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandReferral> findByInlandRef(String inlandRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReferral> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReferral> findByVoyageRef(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandReferral> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandReferral> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandReferral> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandReferral> findByInlandRef2(String inlandRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReferral> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandReferral> findByInlandRef3(String inlandRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<InlandReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<InlandReferral> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<InlandReferral> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandReferral> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandReferral> findByInlandRef4(String inlandRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReferral> findByInlandRef5(String inlandRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReferral> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandReferral> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, INLAND_REF, VESSEL_NAME, VOYAGE_REF, SETTLEMENT_DATE FROM QNM.INLAND_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
