/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInsuredRepository - generated from the policy administration domain model; maintained by hand since 2016-09-01.
 */
package com.quenmoor.claims.fleet;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags fleet insured after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-01-05
 */
@Repository
public class FleetInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetInsured> MAPPER = (rs, row) -> {
        FleetInsured entity = new FleetInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public FleetInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetInsured> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetInsured> findByContainerCount(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInsured> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetInsured> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetInsured> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInsured> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInsured> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInsured> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetInsured> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInsured> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<FleetInsured> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<FleetInsured> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetInsured> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetInsured> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetInsured> findByInsuredNo3(String insuredNo) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<FleetInsured> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInsured> findByFleetRef(String fleetRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInsured> findByInsuredNo4(String insuredNo) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<FleetInsured> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInsured> findByFleetRef2(String fleetRef) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetInsured> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetInsured> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetInsured> findByContainerCount5(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetInsured> findByContainerCount6(int containerCount) {
        String sql = "SELECT INSURED_NO, FLEET_REF, CREATED_BY, CONTAINER_COUNT, CARGO_CLASS FROM QNM.FLEET_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
