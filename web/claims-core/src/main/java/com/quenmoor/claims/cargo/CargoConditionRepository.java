/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoConditionRepository - generated from the policy administration domain model; maintained by hand since 2011-09-22.
 */
package com.quenmoor.claims.cargo;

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
 * Component that validates cargo condition for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2007-03-19
 */
@Repository
public class CargoConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCondition> MAPPER = (rs, row) -> {
        CargoCondition entity = new CargoCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public CargoConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCondition> findByQuantity(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoCondition> findByCargoRef(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCondition> findByVesselName(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoCondition> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByCargoRef3(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCondition> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByVesselName2(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByQuantity2(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoCondition> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCondition> findByCargoRef4(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByCargoRef5(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<CargoCondition> findByContainerCount(int containerCount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCondition> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoCondition> findByContainerCount2(int containerCount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCondition> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoCondition> findByVesselName3(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByContainerCount3(int containerCount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCondition> findByCargoRef6(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<CargoCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<CargoCondition> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCondition> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCondition> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCondition> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoCondition> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoCondition> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoCondition> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoCondition> findByCargoRef7(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByVesselName4(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCondition> findByQuantity3(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<CargoCondition> findByCargoRef8(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByQuantity4(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByVesselName5(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCondition> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByVesselName6(String vesselName) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<CargoCondition> findByCargoRef9(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoCondition> findByQuantity5(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByCargoRef10(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByContainerCount4(int containerCount) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoCondition> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCondition> findByQuantity6(int quantity) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCondition> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoCondition> findByCargoRef11(String cargoRef) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCondition> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, CARGO_REF, CONTAINER_COUNT, CREATED_TS, CREATED_BY FROM QNM.CARGO_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
