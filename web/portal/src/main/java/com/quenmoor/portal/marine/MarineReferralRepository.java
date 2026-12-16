/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineReferralRepository - generated from the policy administration domain model; maintained by hand since 2021-01-26.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses marine referral once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2004-03-12
 */
@Repository
public class MarineReferralRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineReferral> MAPPER = (rs, row) -> {
        MarineReferral entity = new MarineReferral();
        entity.setReferralNo(rs.getString("REFERRAL_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public MarineReferralRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineReferral> findByReferralNo(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findByMarineRef(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReferral> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByStatusCode(String statusCode) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReferral> findByStatusCode2(String statusCode) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReferral> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReferral> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReferral> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReferral> findByMarineRef2(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByMarineRef3(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByReferralNo2(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReferral> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReferral> findByReferralNo3(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineReferral> findByTreatyRef(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReferral> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReferral> findByReferralNo4(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findByStatusCode3(String statusCode) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReferral> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineReferral> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByMarineRef4(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReferral> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByMarineRef5(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByStatusCode4(String statusCode) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReferral> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByStatusCode5(String statusCode) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineReferral> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReferral> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineReferral> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineReferral> findByMarineRef6(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineReferral> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineReferral> findByMarineRef7(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByReferralNo5(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineReferral> findByMarineRef8(String marineRef) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineReferral> findByReferralNo6(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

    public List<MarineReferral> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineReferral> findByReferralNo7(String referralNo) {
        String sql = "SELECT REFERRAL_NO, MARINE_REF, TREATY_REF, RATE_PCT, LIEN_FLAG FROM QNM.MARINE_REFERRAL WHERE REFERRAL_NO = ?";
        return jdbc.query(sql, MAPPER, referralNo);
    }

}
