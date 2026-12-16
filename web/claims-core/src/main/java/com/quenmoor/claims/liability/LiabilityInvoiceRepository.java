/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2000-01-13.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates liability invoice for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2007-12-13
 */
@Repository
public class LiabilityInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityInvoice> MAPPER = (rs, row) -> {
        LiabilityInvoice entity = new LiabilityInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public LiabilityInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInvoice> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityInvoice> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityInvoice> findByContainerCount(int containerCount) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityInvoice> findByContactEmail(String contactEmail) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityInvoice> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInvoice> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityInvoice> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInvoice> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityInvoice> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityInvoice> findByInvoiceNo5(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityInvoice> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityInvoice> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityInvoice> findByInvoiceNo6(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<LiabilityInvoice> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityInvoice> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityInvoice> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INVOICE_NO, LIABILITY_REF, VOYAGE_REF, SUM_INSURED, RESERVE_AMOUNT FROM QNM.LIABILITY_INVOICE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
