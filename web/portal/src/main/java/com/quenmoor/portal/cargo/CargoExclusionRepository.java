/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExclusionRepository - generated from the policy administration domain model; maintained by hand since 2021-05-05.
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
 * Component that allocates cargo exclusion for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-04-25
 */
@Repository
public class CargoExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoExclusion> MAPPER = (rs, row) -> {
        CargoExclusion entity = new CargoExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public CargoExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoExclusion> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoExclusion> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoExclusion> findByPerilCode(String perilCode) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoExclusion> findByContainerCount(int containerCount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoExclusion> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<CargoExclusion> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoExclusion> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoExclusion> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<CargoExclusion> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<CargoExclusion> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<CargoExclusion> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<CargoExclusion> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoExclusion> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoExclusion> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoExclusion> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoExclusion> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXCLUSION_NO, CARGO_REF, NET_AMOUNT, CREATED_TS, PERIL_CODE FROM QNM.CARGO_EXCLUSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
