/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 2025-01-20.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts transit retrocession so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1994-02-20
 */
@Repository
public class TransitRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitRetrocession> MAPPER = (rs, row) -> {
        TransitRetrocession entity = new TransitRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public TransitRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitRetrocession> findByContactEmail(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRetrocession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRetrocession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRetrocession> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<TransitRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<TransitRetrocession> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRetrocession> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitRetrocession> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitRetrocession> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitRetrocession> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRetrocession> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRetrocession> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitRetrocession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitRetrocession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitRetrocession> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitRetrocession> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRetrocession> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, TRANSIT_REF, SURVEYOR_REF, EXPIRY_DATE, GROSS_AMOUNT FROM QNM.TRANSIT_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
