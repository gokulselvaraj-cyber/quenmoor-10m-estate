/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceReferralRepository - generated from the policy administration domain model; maintained by hand since 1996-01-06.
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
 * Component that allocates reinsurance referral so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-08-15
 */
@Repository
public class ReinsuranceReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceReferral> MAPPER = (rs, row) -> {
        ReinsuranceReferral entity = new ReinsuranceReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public ReinsuranceReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceReferral> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceReferral> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceReferral> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<ReinsuranceReferral> findByTreatyRef(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceReferral> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReferral> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceReferral> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReferral> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceReferral> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<ReinsuranceReferral> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceReferral> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceReferral> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceReferral> findByLineCount(int lineCount) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceReferral> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReferral> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceReferral> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceReferral> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceReferral> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByLineCount2(int lineCount) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceReferral> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceReferral> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceReferral> findByStatusCode(String statusCode) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceReferral> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceReferral> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceReferral> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceReferral> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceReferral> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceReferral> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceReferral> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, REINSURANCE_REF, GROSS_AMOUNT, STATUS_CODE, SUM_INSURED FROM QNM.REINSURANCE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
