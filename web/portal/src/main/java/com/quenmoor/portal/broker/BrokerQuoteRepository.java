/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerQuoteRepository - generated from the policy administration domain model; maintained by hand since 2005-02-21.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses broker quote before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2007-03-02
 */
@Repository
public class BrokerQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerQuote> MAPPER = (rs, row) -> {
        BrokerQuote entity = new BrokerQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public BrokerQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<BrokerQuote> findByTreatyRef(String treatyRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerQuote> findByPerilCode(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerQuote> findByPerilCode2(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerQuote> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerQuote> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerQuote> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerQuote> findByPerilCode3(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByPerilCode4(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerQuote> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerQuote> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerQuote> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerQuote> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerQuote> findByBrokerRef(String brokerRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerQuote> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerQuote> findByPerilCode5(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerQuote> findByPriority(int priority) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerQuote> findByPerilCode6(String perilCode) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerQuote> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, BROKER_REF, EFFECTIVE_DATE, RESERVE_AMOUNT, TREATY_REF FROM QNM.BROKER_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

}
