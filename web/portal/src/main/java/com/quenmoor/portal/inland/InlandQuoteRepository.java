/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandQuoteRepository - generated from the policy administration domain model; maintained by hand since 2016-05-22.
 */
package com.quenmoor.portal.inland;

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
 * Component that flags inland quote before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1999-05-11
 */
@Repository
public class InlandQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandQuote> MAPPER = (rs, row) -> {
        InlandQuote entity = new InlandQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public InlandQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<InlandQuote> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandQuote> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandQuote> findByTreatyRef(String treatyRef) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandQuote> findByInlandRef(String inlandRef) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<InlandQuote> findByLineCount(int lineCount) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandQuote> findByInlandRef2(String inlandRef) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandQuote> findByLineCount2(int lineCount) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandQuote> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<InlandQuote> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandQuote> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandQuote> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandQuote> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandQuote> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandQuote> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, TREATY_REF FROM QNM.INLAND_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
