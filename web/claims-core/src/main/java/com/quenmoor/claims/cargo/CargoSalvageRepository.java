/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSalvageRepository - generated from the policy administration domain model; maintained by hand since 1994-12-08.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates cargo salvage for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2023-09-27
 */
@Repository
public class CargoSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoSalvage> MAPPER = (rs, row) -> {
        CargoSalvage entity = new CargoSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public CargoSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoSalvage> findByCargoClass(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByRemarks(String remarks) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoSalvage> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoSalvage> findByPriority(int priority) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoSalvage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByRemarks2(String remarks) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoSalvage> findByCreatedBy(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoSalvage> findByCountryCode(String countryCode) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSalvage> findByCargoRef(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSalvage> findByCountryCode2(String countryCode) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSalvage> findByCountryCode3(String countryCode) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSalvage> findByCountryCode4(String countryCode) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSalvage> findByCountryCode5(String countryCode) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByCargoRef2(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSalvage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSalvage> findByCargoClass4(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByPriority2(int priority) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoSalvage> findByPriority3(int priority) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoSalvage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoSalvage> findByCargoRef3(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSalvage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoSalvage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoSalvage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoSalvage> findByPriority4(int priority) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoSalvage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByPriority5(int priority) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoSalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findBySalvageNo6(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoSalvage> findBySalvageNo7(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoSalvage> findBySalvageNo8(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoSalvage> findBySalvageNo9(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoSalvage> findByCreatedBy4(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByCargoRef4(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSalvage> findByCreatedBy5(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSalvage> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSalvage> findBySalvageNo10(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<CargoSalvage> findByCreatedBy6(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoSalvage> findByCargoClass5(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByCargoClass6(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByCargoRef5(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoSalvage> findByCreatedBy7(String createdBy) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoSalvage> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoSalvage> findByCargoClass7(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoSalvage> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoSalvage> findByCargoClass8(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoSalvage> findByCargoRef6(String cargoRef) {
        String sql = "SELECT SALVAGE_NO, CARGO_REF, COUNTRY_CODE, RESERVE_AMOUNT, NET_AMOUNT FROM QNM.CARGO_SALVAGE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
