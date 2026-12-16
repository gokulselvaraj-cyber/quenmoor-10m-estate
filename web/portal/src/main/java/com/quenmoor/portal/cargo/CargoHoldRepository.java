/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoHoldRepository - generated from the policy administration domain model; maintained by hand since 1994-03-15.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads cargo hold so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-07-08
 */
@Repository
public class CargoHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoHold> MAPPER = (rs, row) -> {
        CargoHold entity = new CargoHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public CargoHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoHold> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoHold> findByCargoRef(String cargoRef) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoHold> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoHold> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoHold> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoHold> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoHold> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoHold> findByCreatedBy(String createdBy) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoHold> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<CargoHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoHold> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoHold> findByContainerCount(int containerCount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoHold> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoHold> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoHold> findByCargoRef2(String cargoRef) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<CargoHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoHold> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoHold> findByCargoRef3(String cargoRef) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoHold> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoHold> findByContainerCount2(int containerCount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoHold> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoHold> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoHold> findByCreatedBy2(String createdBy) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoHold> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoHold> findByRemarks(String remarks) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoHold> findByCargoRef4(String cargoRef) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoHold> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoHold> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoHold> findByCreatedBy3(String createdBy) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoHold> findByCargoRef5(String cargoRef) {
        String sql = "SELECT HOLD_NO, CARGO_REF, CONTAINER_COUNT, LINE_COUNT, SETTLEMENT_DATE FROM QNM.CARGO_HOLD WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
