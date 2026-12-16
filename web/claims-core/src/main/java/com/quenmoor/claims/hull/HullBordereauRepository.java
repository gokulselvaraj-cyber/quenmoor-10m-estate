/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullBordereauRepository - generated from the policy administration domain model; maintained by hand since 2023-12-20.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves hull bordereau for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2024-01-25
 */
@Repository
public class HullBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullBordereau> MAPPER = (rs, row) -> {
        HullBordereau entity = new HullBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public HullBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullBordereau> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullBordereau> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullBordereau> findByQuantity(int quantity) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullBordereau> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullBordereau> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullBordereau> findByPriority(int priority) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<HullBordereau> findByQuantity2(int quantity) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullBordereau> findByContactEmail(String contactEmail) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullBordereau> findByHullRef(String hullRef) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullBordereau> findByBordereauNo2(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<HullBordereau> findByCountryCode(String countryCode) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullBordereau> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullBordereau> findByPriority2(int priority) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullBordereau> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullBordereau> findByBordereauNo3(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<HullBordereau> findByPriority3(int priority) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullBordereau> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, HULL_REF, QUANTITY, COUNTRY_CODE, CANCELLED_FLAG FROM QNM.HULL_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
