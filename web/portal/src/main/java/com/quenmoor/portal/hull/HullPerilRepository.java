/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPerilRepository - generated from the policy administration domain model; maintained by hand since 2022-08-26.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses hull peril ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1995-08-03
 */
@Repository
public class HullPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullPeril> MAPPER = (rs, row) -> {
        HullPeril entity = new HullPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public HullPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullPeril> findByVesselName(String vesselName) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPeril> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullPeril> findByHullRef(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByContainerCount(int containerCount) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullPeril> findByHullRef2(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullPeril> findByPerilCode(String perilCode) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullPeril> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPeril> findByContainerCount2(int containerCount) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullPeril> findByHullRef3(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByInsuredName(String insuredName) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPeril> findByContainerCount3(int containerCount) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullPeril> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<HullPeril> findByHullRef4(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<HullPeril> findByHullRef5(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByInsuredName2(String insuredName) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPeril> findByPriority(int priority) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPeril> findByPerilCode2(String perilCode) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullPeril> findByPerilCode3(String perilCode) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullPeril> findByVesselName2(String vesselName) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullPeril> findByPriority2(int priority) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPeril> findByQuantity(int quantity) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullPeril> findByHullRef6(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByHullRef7(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByHullRef8(String hullRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<HullPeril> findByPriority3(int priority) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPeril> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullPeril> findByPerilCode4(String perilCode) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullPeril> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullPeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, HULL_REF, CONTAINER_COUNT, CREATED_TS, PRIORITY FROM QNM.HULL_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

}
