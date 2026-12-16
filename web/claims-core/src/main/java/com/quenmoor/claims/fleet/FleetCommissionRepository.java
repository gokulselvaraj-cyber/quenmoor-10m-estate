/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCommissionRepository - generated from the policy administration domain model; maintained by hand since 2023-07-03.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates fleet commission for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2008-02-22
 */
@Repository
public class FleetCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCommission> MAPPER = (rs, row) -> {
        FleetCommission entity = new FleetCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public FleetCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCommission> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCommission> findByCargoClass(String cargoClass) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetCommission> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCommission> findByCreatedBy(String createdBy) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetCommission> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCommission> findByVoyageRef(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetCommission> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCommission> findByBrokerRef(String brokerRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetCommission> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetCommission> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCommission> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCommission> findByCreatedBy2(String createdBy) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetCommission> findByCreatedBy3(String createdBy) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetCommission> findByInsuredName(String insuredName) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCommission> findByFleetRef(String fleetRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCommission> findByCreatedBy4(String createdBy) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<FleetCommission> findByCargoClass2(String cargoClass) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetCommission> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetCommission> findByQuantity(int quantity) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetCommission> findByFleetRef2(String fleetRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCommission> findByFleetRef3(String fleetRef) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCommission> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetCommission> findByInsuredName2(String insuredName) {
        String sql = "SELECT COMMISSION_NO, FLEET_REF, INSURED_NAME, GROSS_AMOUNT, CREATED_BY FROM QNM.FLEET_COMMISSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
