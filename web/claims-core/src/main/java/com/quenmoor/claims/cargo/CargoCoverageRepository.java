/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCoverageRepository - generated from the policy administration domain model; maintained by hand since 2022-08-13.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags cargo coverage after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2019-03-11
 */
@Repository
public class CargoCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCoverage> MAPPER = (rs, row) -> {
        CargoCoverage entity = new CargoCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public CargoCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCoverage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCoverage> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoCoverage> findByInsuredName(String insuredName) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCoverage> findByRemarks(String remarks) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCoverage> findByCargoRef(String cargoRef) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<CargoCoverage> findByCoverageNo2(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<CargoCoverage> findByContactEmail(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoCoverage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoCoverage> findByInsuredName2(String insuredName) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCoverage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCoverage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCoverage> findByCargoRef2(String cargoRef) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCoverage> findByVesselName(String vesselName) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCoverage> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoCoverage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCoverage> findByRemarks2(String remarks) {
        String sql = "SELECT COVERAGE_NO, CARGO_REF, CONTACT_EMAIL, VESSEL_NAME, CONTAINER_COUNT FROM QNM.CARGO_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
