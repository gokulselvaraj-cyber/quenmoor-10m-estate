/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2009-08-03.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses reinsurance invoice when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2016-09-01
 */
@Repository
public class ReinsuranceInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceInvoice> MAPPER = (rs, row) -> {
        ReinsuranceInvoice entity = new ReinsuranceInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public ReinsuranceInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceInvoice> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInvoice> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceInvoice> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceInvoice> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceInvoice> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInvoice> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ReinsuranceInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ReinsuranceInvoice> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceInvoice> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInvoice> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ReinsuranceInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ReinsuranceInvoice> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceInvoice> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceInvoice> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInvoice> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, REINSURANCE_REF, LIEN_FLAG, TREATY_REF, BROKER_REF FROM QNM.REINSURANCE_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
