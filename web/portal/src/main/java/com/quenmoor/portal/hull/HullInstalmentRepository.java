/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2007-01-21.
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
 * Component that loads hull instalment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-08-09
 */
@Repository
public class HullInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullInstalment> MAPPER = (rs, row) -> {
        HullInstalment entity = new HullInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public HullInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullInstalment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullInstalment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInstalment> findByHullRef(String hullRef) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullInstalment> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullInstalment> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullInstalment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<HullInstalment> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByInstalmentNo6(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<HullInstalment> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, HULL_REF, CANCELLED_FLAG, COUNTRY_CODE, DEDUCTIBLE_AMOUNT FROM QNM.HULL_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
