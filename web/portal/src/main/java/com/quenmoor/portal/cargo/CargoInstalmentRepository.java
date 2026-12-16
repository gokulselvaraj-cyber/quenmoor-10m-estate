/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2006-02-26.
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
 * Component that posts cargo instalment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2020-07-04
 */
@Repository
public class CargoInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoInstalment> MAPPER = (rs, row) -> {
        CargoInstalment entity = new CargoInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public CargoInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoInstalment> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<CargoInstalment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInstalment> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoInstalment> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoInstalment> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoInstalment> findByStatusCode(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<CargoInstalment> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoInstalment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInstalment> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoInstalment> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<CargoInstalment> findByCargoRef(String cargoRef) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<CargoInstalment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInstalment> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoInstalment> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoInstalment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoInstalment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoInstalment> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoInstalment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInstalment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoInstalment> findByCargoRef2(String cargoRef) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInstalment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInstalment> findByCargoRef3(String cargoRef) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoInstalment> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoInstalment> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoInstalment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoInstalment> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSTALMENT_NO, CARGO_REF, CARGO_CLASS, CANCELLED_FLAG, SETTLEMENT_DATE FROM QNM.CARGO_INSTALMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
