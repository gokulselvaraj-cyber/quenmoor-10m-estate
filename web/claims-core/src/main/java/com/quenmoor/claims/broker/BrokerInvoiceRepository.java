/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2013-03-23.
 */
package com.quenmoor.claims.broker;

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
 * Component that allocates broker invoice for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2018-06-01
 */
@Repository
public class BrokerInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerInvoice> MAPPER = (rs, row) -> {
        BrokerInvoice entity = new BrokerInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public BrokerInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerInvoice> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInvoice> findByCountryCode(String countryCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerInvoice> findByPriority(int priority) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByPriority2(int priority) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerInvoice> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerInvoice> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInvoice> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInvoice> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerInvoice> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerInvoice> findByLineCount(int lineCount) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerInvoice> findByPriority3(int priority) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerInvoice> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerInvoice> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerInvoice> findByInvoiceNo5(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerInvoice> findByInvoiceNo6(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<BrokerInvoice> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, BROKER_REF, UPDATED_TS, EFFECTIVE_DATE, PRIORITY FROM QNM.BROKER_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
