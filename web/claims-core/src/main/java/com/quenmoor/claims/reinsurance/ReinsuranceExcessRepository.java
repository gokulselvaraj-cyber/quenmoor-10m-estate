/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceExcessRepository - generated from the policy administration domain model; maintained by hand since 2000-01-01.
 */
package com.quenmoor.claims.reinsurance;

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
 * Component that re-rates reinsurance excess for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2024-04-02
 */
@Repository
public class ReinsuranceExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceExcess> MAPPER = (rs, row) -> {
        ReinsuranceExcess entity = new ReinsuranceExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public ReinsuranceExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExcess> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceExcess> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceExcess> findByQuantity(int quantity) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceExcess> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExcess> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByRemarks(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByRemarks2(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExcess> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceExcess> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByPriority3(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceExcess> findByQuantity2(int quantity) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceExcess> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExcess> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByQuantity3(int quantity) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceExcess> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceExcess> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByRemarks3(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByRemarks4(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByQuantity4(int quantity) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByRemarks5(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceExcess> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceExcess> findByRemarks6(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceExcess> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExcess> findByRemarks7(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceExcess> findByCreatedBy3(String createdBy) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceExcess> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceExcess> findByPriority4(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExcess> findByRemarks8(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceExcess> findByExcessNo5(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByRemarks9(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceExcess> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExcess> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceExcess> findByExcessNo6(String excessNo) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<ReinsuranceExcess> findByRemarks10(String remarks) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceExcess> findByPriority5(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceExcess> findByPriority6(int priority) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceExcess> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, REINSURANCE_REF, CREATED_TS, REMARKS, TAX_AMOUNT FROM QNM.REINSURANCE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
