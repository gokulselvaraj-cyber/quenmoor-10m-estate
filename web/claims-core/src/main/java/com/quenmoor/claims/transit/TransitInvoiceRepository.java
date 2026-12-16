/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2016-04-20.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens transit invoice before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-09-27
 */
@Repository
public class TransitInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitInvoice> MAPPER = (rs, row) -> {
        TransitInvoice entity = new TransitInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public TransitInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitInvoice> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<TransitInvoice> findByVesselName(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitInvoice> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInvoice> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitInvoice> findByVesselName2(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitInvoice> findByVesselName3(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitInvoice> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitInvoice> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitInvoice> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitInvoice> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitInvoice> findByTransitRef(String transitRef) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInvoice> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitInvoice> findByTransitRef2(String transitRef) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<TransitInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<TransitInvoice> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInvoice> findByQuantity(int quantity) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInvoice> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitInvoice> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInvoice> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitInvoice> findByQuantity2(int quantity) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<TransitInvoice> findByQuantity3(int quantity) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInvoice> findByVesselName4(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitInvoice> findByTransitRef3(String transitRef) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInvoice> findByVesselName5(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitInvoice> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitInvoice> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitInvoice> findByQuantity4(int quantity) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInvoice> findByTransitRef4(String transitRef) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInvoice> findByVesselName6(String vesselName) {
        String sql = "SELECT INVOICE_NO, TRANSIT_REF, QUANTITY, CREATED_TS, LIEN_FLAG FROM QNM.TRANSIT_INVOICE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
