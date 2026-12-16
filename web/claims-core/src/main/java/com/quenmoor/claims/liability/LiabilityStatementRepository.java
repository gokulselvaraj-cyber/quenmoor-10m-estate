/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityStatementRepository - generated from the policy administration domain model; maintained by hand since 1998-06-11.
 */
package com.quenmoor.claims.liability;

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
 * Component that enriches liability statement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2005-06-20
 */
@Repository
public class LiabilityStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityStatement> MAPPER = (rs, row) -> {
        LiabilityStatement entity = new LiabilityStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public LiabilityStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityStatement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityStatement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityStatement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityStatement> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityStatement> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityStatement> findByContactEmail(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityStatement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<LiabilityStatement> findByContactEmail3(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityStatement> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByContactEmail4(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByContactEmail5(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityStatement> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityStatement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityStatement> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityStatement> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findByContactEmail6(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityStatement> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<LiabilityStatement> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityStatement> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<LiabilityStatement> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityStatement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityStatement> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityStatement> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityStatement> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<LiabilityStatement> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityStatement> findByContactEmail7(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByContactEmail8(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityStatement> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityStatement> findByContactEmail9(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityStatement> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityStatement> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, LIABILITY_REF, EFFECTIVE_DATE, RATE_PCT, SUM_INSURED FROM QNM.LIABILITY_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
