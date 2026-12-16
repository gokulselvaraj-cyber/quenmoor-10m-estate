/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2017-06-08.
 */
package com.quenmoor.claims.hull;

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
 * Component that posts hull invoice for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1999-05-26
 */
@Repository
public class HullInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullInvoice> MAPPER = (rs, row) -> {
        HullInvoice entity = new HullInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public HullInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullInvoice> findByHullRef(String hullRef) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInvoice> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullInvoice> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullInvoice> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<HullInvoice> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInvoice> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullInvoice> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullInvoice> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullInvoice> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullInvoice> findByHullRef2(String hullRef) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInvoice> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INVOICE_NO, HULL_REF, APPROVED_FLAG, NET_AMOUNT, PORT_OF_DISCHARGE FROM QNM.HULL_INVOICE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
