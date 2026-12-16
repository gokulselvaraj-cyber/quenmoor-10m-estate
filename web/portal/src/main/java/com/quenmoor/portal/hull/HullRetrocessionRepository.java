/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 2009-12-06.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates hull retrocession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2020-02-09
 */
@Repository
public class HullRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullRetrocession> MAPPER = (rs, row) -> {
        HullRetrocession entity = new HullRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public HullRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullRetrocession> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullRetrocession> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullRetrocession> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullRetrocession> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullRetrocession> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullRetrocession> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullRetrocession> findByCountryCode(String countryCode) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullRetrocession> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullRetrocession> findByPriority(int priority) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRetrocession> findByRemarks(String remarks) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullRetrocession> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullRetrocession> findByHullRef(String hullRef) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<HullRetrocession> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullRetrocession> findByCreatedBy(String createdBy) {
        String sql = "SELECT RETROCESSION_NO, HULL_REF, CARGO_CLASS, EXPIRY_DATE, REMARKS FROM QNM.HULL_RETROCESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
