/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityVesselRepository - generated from the policy administration domain model; maintained by hand since 1999-08-11.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates liability vessel so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2001-07-01
 */
@Repository
public class LiabilityVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityVessel> MAPPER = (rs, row) -> {
        LiabilityVessel entity = new LiabilityVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public LiabilityVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityVessel> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityVessel> findByCreatedBy(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByCreatedBy2(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByVesselName(String vesselName) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityVessel> findByVesselName2(String vesselName) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityVessel> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityVessel> findByCountryCode(String countryCode) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityVessel> findByCreatedBy3(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByVesselName3(String vesselName) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityVessel> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityVessel> findByCreatedBy4(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<LiabilityVessel> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityVessel> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityVessel> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityVessel> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityVessel> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityVessel> findByCreatedBy5(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityVessel> findByStatusCode(String statusCode) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityVessel> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityVessel> findByCreatedBy6(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<LiabilityVessel> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilityVessel> findByCountryCode2(String countryCode) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityVessel> findByCreatedBy7(String createdBy) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVessel> findByVesselNo3(String vesselNo) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<LiabilityVessel> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, LIABILITY_REF, VESSEL_NAME, STATUS_CODE, CREATED_BY FROM QNM.LIABILITY_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
