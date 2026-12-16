/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAdjusterRepository - generated from the policy administration domain model; maintained by hand since 2012-04-22.
 */
package com.quenmoor.portal.transit;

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
 * Component that posts transit adjuster for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2010-04-11
 */
@Repository
public class TransitAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitAdjuster> MAPPER = (rs, row) -> {
        TransitAdjuster entity = new TransitAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public TransitAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitAdjuster> findByTransitRef(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByCargoClass(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitAdjuster> findByTransitRef2(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAdjuster> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByAdjusterNo3(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByAdjusterNo4(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitAdjuster> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAdjuster> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitAdjuster> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByTransitRef3(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitAdjuster> findByAdjusterNo5(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitAdjuster> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByTransitRef4(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByTransitRef5(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByAdjusterNo6(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByTransitRef6(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByTransitRef7(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitAdjuster> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitAdjuster> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitAdjuster> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitAdjuster> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitAdjuster> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitAdjuster> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAdjuster> findByTransitRef8(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitAdjuster> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitAdjuster> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitAdjuster> findByTransitRef9(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByTransitRef10(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitAdjuster> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitAdjuster> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByTransitRef11(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitAdjuster> findByTransitRef12(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAdjuster> findByAdjusterNo7(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<TransitAdjuster> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitAdjuster> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitAdjuster> findByTransitRef13(String transitRef) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAdjuster> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT ADJUSTER_NO, TRANSIT_REF, RESERVE_AMOUNT, SURVEYOR_REF, CARGO_CLASS FROM QNM.TRANSIT_ADJUSTER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
