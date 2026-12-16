/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoVesselRepository - generated from the policy administration domain model; maintained by hand since 2013-04-12.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags cargo vessel ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2024-03-26
 */
@Repository
public class CargoVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoVessel> MAPPER = (rs, row) -> {
        CargoVessel entity = new CargoVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public CargoVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoVessel> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoVessel> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoVessel> findByVesselName(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<CargoVessel> findByCargoRef(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByCargoRef2(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoVessel> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoVessel> findByPerilCode(String perilCode) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoVessel> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoVessel> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoVessel> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<CargoVessel> findByVesselName2(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoVessel> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByCargoRef3(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoVessel> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoVessel> findByVesselName3(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByCargoRef4(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByPerilCode2(String perilCode) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoVessel> findByCargoRef5(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoVessel> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoVessel> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoVessel> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoVessel> findByCargoRef6(String cargoRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoVessel> findByPerilCode3(String perilCode) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoVessel> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoVessel> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoVessel> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoVessel> findByVesselName4(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoVessel> findByVesselName5(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoVessel> findByVesselName6(String vesselName) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoVessel> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoVessel> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoVessel> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoVessel> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoVessel> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, CARGO_REF, PERIL_CODE, NET_AMOUNT, CREATED_TS FROM QNM.CARGO_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
