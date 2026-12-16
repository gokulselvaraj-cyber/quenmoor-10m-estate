/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2014-02-01.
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
 * Component that loads fleet deductible so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-04-10
 */
@Repository
public class FleetDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetDeductible> MAPPER = (rs, row) -> {
        FleetDeductible entity = new FleetDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public FleetDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetDeductible> findByQuantity(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findByLineCount(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByQuantity2(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetDeductible> findByCargoClass(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findByStatusCode(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<FleetDeductible> findByVesselName(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByFleetRef(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDeductible> findByLineCount2(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetDeductible> findByVesselName2(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByDeductibleNo2(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<FleetDeductible> findByCargoClass2(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByCargoClass3(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDeductible> findByCargoClass4(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetDeductible> findByFleetRef2(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByVesselName3(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByQuantity3(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findByStatusCode2(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetDeductible> findByStatusCode3(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findByVesselName4(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByQuantity4(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByPriority(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetDeductible> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDeductible> findByFleetRef3(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByFleetRef4(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByStatusCode4(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findByVesselName5(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByVesselName6(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByVesselName7(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetDeductible> findByVesselName8(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByVesselName9(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByPriority2(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetDeductible> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetDeductible> findByCargoClass5(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByStatusCode5(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetDeductible> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetDeductible> findByQuantity5(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findByPriority3(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetDeductible> findByLineCount3(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByStatusCode6(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findByVesselName10(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDeductible> findByStatusCode7(String statusCode) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetDeductible> findByPriority4(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetDeductible> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetDeductible> findByFleetRef5(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByDeductibleNo3(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<FleetDeductible> findByLineCount4(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByLineCount5(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByCargoClass6(String cargoClass) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetDeductible> findByLineCount6(int lineCount) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDeductible> findByFleetRef6(String fleetRef) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDeductible> findByQuantity6(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetDeductible> findByPriority5(int priority) {
        String sql = "SELECT DEDUCTIBLE_NO, FLEET_REF, SUM_INSURED, RATE_PCT, CARGO_CLASS FROM QNM.FLEET_DEDUCTIBLE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
