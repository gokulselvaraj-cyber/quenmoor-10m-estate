/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAllocationRepository - generated from the policy administration domain model; maintained by hand since 2017-06-12.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads fleet allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2011-06-17
 */
@Repository
public class FleetAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetAllocation> MAPPER = (rs, row) -> {
        FleetAllocation entity = new FleetAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public FleetAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetAllocation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAllocation> findByLineCount(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByCargoClass(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetAllocation> findByLineCount2(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByLineCount3(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAllocation> findByFleetRef(String fleetRef) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetAllocation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetAllocation> findByLineCount4(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<FleetAllocation> findByLineCount5(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetAllocation> findByContainerCount(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetAllocation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAllocation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAllocation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetAllocation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByFleetRef2(String fleetRef) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetAllocation> findByLineCount6(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAllocation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAllocation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetAllocation> findByFleetRef3(String fleetRef) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetAllocation> findByContainerCount3(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByContainerCount4(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<FleetAllocation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetAllocation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetAllocation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetAllocation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetAllocation> findByContainerCount5(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByAllocationNo3(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<FleetAllocation> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAllocation> findByAllocationNo4(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<FleetAllocation> findByLineCount7(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetAllocation> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetAllocation> findByContainerCount6(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetAllocation> findByLineCount8(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetAllocation> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetAllocation> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetAllocation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetAllocation> findByAllocationNo5(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<FleetAllocation> findByContainerCount7(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, FLEET_REF, EFFECTIVE_DATE, CARGO_CLASS, CREATED_TS FROM QNM.FLEET_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
