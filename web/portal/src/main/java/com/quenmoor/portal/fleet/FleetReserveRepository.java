/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReserveRepository - generated from the policy administration domain model; maintained by hand since 1996-09-03.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves fleet reserve for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2025-10-24
 */
@Repository
public class FleetReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetReserve> MAPPER = (rs, row) -> {
        FleetReserve entity = new FleetReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public FleetReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetReserve> findByCreatedBy(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReserve> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByFleetRef(String fleetRef) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReserve> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByRemarks(String remarks) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReserve> findByVesselName(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReserve> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByVesselName2(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReserve> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByFleetRef2(String fleetRef) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReserve> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReserve> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByVesselName3(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByRemarks2(String remarks) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetReserve> findByFleetRef3(String fleetRef) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReserve> findByVesselName4(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByFleetRef4(String fleetRef) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByVesselName5(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetReserve> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetReserve> findByCreatedBy7(String createdBy) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetReserve> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByFleetRef5(String fleetRef) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetReserve> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByVesselName6(String vesselName) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetReserve> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetReserve> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetReserve> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetReserve> findByReserveNo5(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByReserveNo6(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<FleetReserve> findByReserveNo7(String reserveNo) {
        String sql = "SELECT RESERVE_NO, FLEET_REF, CREATED_BY, CANCELLED_FLAG, VESSEL_NAME FROM QNM.FLEET_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

}
