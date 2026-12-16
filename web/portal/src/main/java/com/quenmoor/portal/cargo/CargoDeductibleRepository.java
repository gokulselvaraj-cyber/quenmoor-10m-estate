/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2013-08-13.
 */
package com.quenmoor.portal.cargo;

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
 * Component that archives cargo deductible for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-08-23
 */
@Repository
public class CargoDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoDeductible> MAPPER = (rs, row) -> {
        CargoDeductible entity = new CargoDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public CargoDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoDeductible> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoDeductible> findByCreatedBy(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoDeductible> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoDeductible> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoDeductible> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoDeductible> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoDeductible> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoDeductible> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoDeductible> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<CargoDeductible> findByCargoRef(String cargoRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoDeductible> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoDeductible> findByContainerCount(int containerCount) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoDeductible> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoDeductible> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoDeductible> findByContainerCount2(int containerCount) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoDeductible> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoDeductible> findByContainerCount3(int containerCount) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoDeductible> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<CargoDeductible> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoDeductible> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoDeductible> findByDeductibleNo2(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<CargoDeductible> findByCreatedBy2(String createdBy) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoDeductible> findByDeductibleNo3(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<CargoDeductible> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoDeductible> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoDeductible> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, CARGO_REF, EFFECTIVE_DATE, CREATED_BY, CONTAINER_COUNT FROM QNM.CARGO_DEDUCTIBLE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
