/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreDocumentRepository - generated from the policy administration domain model; maintained by hand since 2008-01-21.
 */
package com.quenmoor.claims.offshore;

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
 * Component that reports on offshore document before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2018-05-21
 */
@Repository
public class OffshoreDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreDocument> MAPPER = (rs, row) -> {
        OffshoreDocument entity = new OffshoreDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public OffshoreDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreDocument> findByCreatedBy(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreDocument> findByLineCount(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreDocument> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByPerilCode(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDocument> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByLineCount2(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDocument> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreDocument> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByLineCount3(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDocument> findByCreatedBy3(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreDocument> findByCreatedBy4(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreDocument> findByCreatedBy5(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreDocument> findByLineCount4(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDocument> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDocument> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreDocument> findByPerilCode2(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDocument> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findByLineCount5(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByDocumentNo3(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findByPerilCode3(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDocument> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDocument> findByPerilCode4(String perilCode) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreDocument> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDocument> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByDocumentNo4(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreDocument> findByDocumentNo5(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDocument> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreDocument> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreDocument> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreDocument> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreDocument> findByDocumentNo6(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<OffshoreDocument> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByCancelledFlag10(boolean cancelledFlag) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreDocument> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreDocument> findByLineCount6(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreDocument> findByCreatedBy6(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, OFFSHORE_REF, LINE_COUNT, RESERVE_AMOUNT, TAX_AMOUNT FROM QNM.OFFSHORE_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
