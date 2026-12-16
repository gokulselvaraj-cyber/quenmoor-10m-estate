/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExposureRepository - generated from the policy administration domain model; maintained by hand since 2013-12-11.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens project exposure so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2014-02-24
 */
@Repository
public class ProjectExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectExposure> MAPPER = (rs, row) -> {
        ProjectExposure entity = new ProjectExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public ProjectExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectExposure> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectExposure> findByProjectRef(String projectRef) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectExposure> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectExposure> findByStatusCode(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectExposure> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectExposure> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<ProjectExposure> findByCargoClass(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectExposure> findByVoyageRef(String voyageRef) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectExposure> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectExposure> findByVesselName(String vesselName) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectExposure> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectExposure> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectExposure> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectExposure> findByCargoClass2(String cargoClass) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectExposure> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectExposure> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectExposure> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectExposure> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXPOSURE_NO, PROJECT_REF, GROSS_WEIGHT_KG, CURRENCY_CODE, BROKER_REF FROM QNM.PROJECT_EXPOSURE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
