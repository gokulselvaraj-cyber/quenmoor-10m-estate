/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetConditionRepository - generated from the policy administration domain model; maintained by hand since 2011-10-20.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags fleet condition so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2023-01-23
 */
@Repository
public class FleetConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCondition> MAPPER = (rs, row) -> {
        FleetCondition entity = new FleetCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public FleetConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCondition> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetCondition> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<FleetCondition> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCondition> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCondition> findByFleetRef(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetCondition> findByRemarks(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByRemarks2(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByVesselName(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByRemarks3(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByRemarks4(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByRemarks5(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<FleetCondition> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByFleetRef4(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<FleetCondition> findByQuantity(int quantity) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCondition> findByVesselName2(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByVesselName3(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByQuantity2(int quantity) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCondition> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetCondition> findByQuantity3(int quantity) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCondition> findByVesselName4(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetCondition> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetCondition> findByVesselName5(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByQuantity4(int quantity) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCondition> findByFleetRef5(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findByRemarks6(String remarks) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCondition> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetCondition> findByQuantity5(int quantity) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCondition> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCondition> findByVesselName6(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByFleetRef6(String fleetRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<FleetCondition> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<FleetCondition> findByVesselName7(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByVesselName8(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findByVesselName9(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetCondition> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCondition> findByVesselName10(String vesselName) {
        String sql = "SELECT CONDITION_NO, FLEET_REF, EFFECTIVE_DATE, QUANTITY, RESERVE_AMOUNT FROM QNM.FLEET_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
