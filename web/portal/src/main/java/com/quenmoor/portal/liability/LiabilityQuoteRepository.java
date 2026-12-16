/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityQuoteRepository - generated from the policy administration domain model; maintained by hand since 2020-04-26.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches liability quote after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2000-05-07
 */
@Repository
public class LiabilityQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityQuote> MAPPER = (rs, row) -> {
        LiabilityQuote entity = new LiabilityQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public LiabilityQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityQuote> findByVoyageRef(String voyageRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityQuote> findByRemarks(String remarks) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByContainerCount(int containerCount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityQuote> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityQuote> findByTreatyRef(String treatyRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByQuoteNo4(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByRemarks2(String remarks) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityQuote> findByQuantity(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByQuoteNo5(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByQuoteNo6(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityQuote> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityQuote> findByQuantity2(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityQuote> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityQuote> findByQuantity3(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityQuote> findByQuoteNo7(String quoteNo) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<LiabilityQuote> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityQuote> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityQuote> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityQuote> findByQuantity4(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityQuote> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityQuote> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityQuote> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityQuote> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityQuote> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByPerilCode(String perilCode) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityQuote> findByRemarks3(String remarks) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityQuote> findByQuantity5(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByQuantity6(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityQuote> findByQuantity7(int quantity) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityQuote> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityQuote> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityQuote> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityQuote> findByPerilCode2(String perilCode) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityQuote> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityQuote> findByLiabilityRef8(String liabilityRef) {
        String sql = "SELECT QUOTE_NO, LIABILITY_REF, GROSS_AMOUNT, REMARKS, VOYAGE_REF FROM QNM.LIABILITY_QUOTE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
