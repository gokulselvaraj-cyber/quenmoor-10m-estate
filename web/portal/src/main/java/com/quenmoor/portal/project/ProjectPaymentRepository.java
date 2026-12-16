/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPaymentRepository - generated from the policy administration domain model; maintained by hand since 2014-07-01.
 */
package com.quenmoor.portal.project;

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
 * Component that reconciles project payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2010-08-22
 */
@Repository
public class ProjectPaymentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectPayment> MAPPER = (rs, row) -> {
        ProjectPayment entity = new ProjectPayment();
        entity.setPaymentNo(rs.getString("PAYMENT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public ProjectPaymentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectPayment> findByPaymentNo(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ProjectPayment> findByProjectRef(String projectRef) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPayment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectPayment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPayment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectPayment> findByCargoClass(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPayment> findByVesselName(String vesselName) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPayment> findByProjectRef2(String projectRef) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPayment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectPayment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectPayment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectPayment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectPayment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectPayment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectPayment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectPayment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPayment> findByVesselName2(String vesselName) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPayment> findByVesselName3(String vesselName) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPayment> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPayment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectPayment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectPayment> findByPaymentNo2(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ProjectPayment> findByProjectRef3(String projectRef) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPayment> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectPayment> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectPayment> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectPayment> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectPayment> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectPayment> findByPaymentNo3(String paymentNo) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE PAYMENT_NO = ?";
        return jdbc.query(sql, MAPPER, paymentNo);
    }

    public List<ProjectPayment> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectPayment> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PAYMENT_NO, PROJECT_REF, BROKER_REF, TAX_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_PAYMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
