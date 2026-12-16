/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceQuoteRepository - generated from the policy administration domain model; maintained by hand since 2015-10-14.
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
 * Component that re-rates reinsurance quote for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2004-11-06
 */
@Repository
public class ReinsuranceQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceQuote> MAPPER = (rs, row) -> {
        ReinsuranceQuote entity = new ReinsuranceQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public ReinsuranceQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceQuote> findByStatusCode(String statusCode) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<ReinsuranceQuote> findByContainerCount(int containerCount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceQuote> findByCargoClass(String cargoClass) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceQuote> findByStatusCode2(String statusCode) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceQuote> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceQuote> findByContainerCount2(int containerCount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceQuote> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceQuote> findByContainerCount3(int containerCount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceQuote> findByCargoClass2(String cargoClass) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceQuote> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceQuote> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceQuote> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceQuote> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<ReinsuranceQuote> findByCargoClass3(String cargoClass) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceQuote> findByContainerCount4(int containerCount) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceQuote> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT QUOTE_NO, REINSURANCE_REF, EXPIRY_DATE, LIEN_FLAG, CONTAINER_COUNT FROM QNM.REINSURANCE_QUOTE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
