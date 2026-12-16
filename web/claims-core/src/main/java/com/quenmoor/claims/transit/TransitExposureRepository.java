/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitExposureRepository - generated from the policy administration domain model; maintained by hand since 2007-07-01.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates transit exposure when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2025-11-11
 */
@Repository
public class TransitExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitExposure> MAPPER = (rs, row) -> {
        TransitExposure entity = new TransitExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public TransitExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitExposure> findByCountryCode(String countryCode) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitExposure> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExposure> findByQuantity(int quantity) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExposure> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitExposure> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitExposure> findByContainerCount(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitExposure> findByQuantity2(int quantity) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExposure> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitExposure> findByStatusCode(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitExposure> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitExposure> findByQuantity3(int quantity) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExposure> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitExposure> findByPriority(int priority) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitExposure> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT EXPOSURE_NO, TRANSIT_REF, CURRENCY_CODE, PORT_OF_LOADING, CONTAINER_COUNT FROM QNM.TRANSIT_EXPOSURE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
