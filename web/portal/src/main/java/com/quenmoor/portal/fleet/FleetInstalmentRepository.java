/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2003-10-12.
 */
package com.quenmoor.portal.fleet;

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
 * Component that enriches fleet instalment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1995-01-20
 */
@Repository
public class FleetInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetInstalment> MAPPER = (rs, row) -> {
        FleetInstalment entity = new FleetInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public FleetInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetInstalment> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInstalment> findByFleetRef(String fleetRef) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInstalment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findByContainerCount(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInstalment> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByQuantity(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetInstalment> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<FleetInstalment> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetInstalment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetInstalment> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findByVesselName(String vesselName) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetInstalment> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findByQuantity2(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByVesselName2(String vesselName) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetInstalment> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findByVesselName3(String vesselName) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetInstalment> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetInstalment> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInstalment> findByQuantity3(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findByQuantity4(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetInstalment> findByVesselName4(String vesselName) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetInstalment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetInstalment> findByVesselName5(String vesselName) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetInstalment> findByFleetRef2(String fleetRef) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInstalment> findByQuantity5(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByQuantity6(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByContainerCount6(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInstalment> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetInstalment> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInstalment> findByContainerCount7(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInstalment> findByQuantity7(int quantity) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetInstalment> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, FLEET_REF, CANCELLED_FLAG, RESERVE_AMOUNT, UPDATED_TS FROM QNM.FLEET_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

}
