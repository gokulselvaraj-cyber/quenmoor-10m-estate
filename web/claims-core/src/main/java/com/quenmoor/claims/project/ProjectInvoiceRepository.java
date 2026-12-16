/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInvoiceRepository - generated from the policy administration domain model; maintained by hand since 2003-01-09.
 */
package com.quenmoor.claims.project;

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
 * Component that extracts project invoice so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2003-03-21
 */
@Repository
public class ProjectInvoiceRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectInvoice> MAPPER = (rs, row) -> {
        ProjectInvoice entity = new ProjectInvoice();
        entity.setInvoiceNo(rs.getString("INVOICE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public ProjectInvoiceRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectInvoice> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInvoice> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByProjectRef(String projectRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInvoice> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectInvoice> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInvoice> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByInvoiceNo(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ProjectInvoice> findByInvoiceNo2(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ProjectInvoice> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInvoice> findByQuantity(int quantity) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectInvoice> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectInvoice> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectInvoice> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectInvoice> findByContactEmail(String contactEmail) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInvoice> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectInvoice> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInvoice> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInvoice> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByProjectRef2(String projectRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInvoice> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectInvoice> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInvoice> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInvoice> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByQuantity2(int quantity) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectInvoice> findByQuantity3(int quantity) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectInvoice> findByProjectRef3(String projectRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInvoice> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectInvoice> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInvoice> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectInvoice> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectInvoice> findByInvoiceNo3(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

    public List<ProjectInvoice> findByQuantity4(int quantity) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectInvoice> findByProjectRef4(String projectRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInvoice> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectInvoice> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectInvoice> findByQuantity5(int quantity) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectInvoice> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInvoice> findByEffectiveDate10(LocalDate effectiveDate) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectInvoice> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInvoice> findByInvoiceNo4(String invoiceNo) {
        String sql = "SELECT INVOICE_NO, PROJECT_REF, SURVEYOR_REF, NET_AMOUNT, TAX_AMOUNT FROM QNM.PROJECT_INVOICE WHERE INVOICE_NO = ?";
        return jdbc.query(sql, MAPPER, invoiceNo);
    }

}
