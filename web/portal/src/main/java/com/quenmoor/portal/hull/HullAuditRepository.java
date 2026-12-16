/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullAuditRepository - generated from the policy administration domain model; maintained by hand since 2016-02-23.
 */
package com.quenmoor.portal.hull;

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
 * Component that recalculates hull audit when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2020-04-03
 */
@Repository
public class HullAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullAudit> MAPPER = (rs, row) -> {
        HullAudit entity = new HullAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public HullAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullAudit> findByHullRef(String hullRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAudit> findByHullRef2(String hullRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAudit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullAudit> findByVesselName(String vesselName) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAudit> findByCargoClass(String cargoClass) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAudit> findByVesselName2(String vesselName) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<HullAudit> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullAudit> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullAudit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullAudit> findByLineCount(int lineCount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullAudit> findByLineCount2(int lineCount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullAudit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullAudit> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullAudit> findByHullRef3(String hullRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAudit> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullAudit> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullAudit> findByCargoClass2(String cargoClass) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAudit> findByVesselName3(String vesselName) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullAudit> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullAudit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAudit> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullAudit> findByLineCount3(int lineCount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullAudit> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullAudit> findByLineCount4(int lineCount) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullAudit> findByCargoClass3(String cargoClass) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAudit> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullAudit> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT AUDIT_NO, HULL_REF, CARGO_CLASS, LINE_COUNT, CREATED_TS FROM QNM.HULL_AUDIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
