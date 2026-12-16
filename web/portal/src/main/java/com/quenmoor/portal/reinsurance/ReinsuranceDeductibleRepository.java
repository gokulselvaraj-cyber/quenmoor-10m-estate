/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDeductibleRepository - generated from the policy administration domain model; maintained by hand since 2001-01-13.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives reinsurance deductible for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-05-10
 */
@Repository
public class ReinsuranceDeductibleRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceDeductible> MAPPER = (rs, row) -> {
        ReinsuranceDeductible entity = new ReinsuranceDeductible();
        entity.setDeductibleNo(rs.getString("DEDUCTIBLE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public ReinsuranceDeductibleRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceDeductible> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDeductible> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDeductible> findByDeductibleNo(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

    public List<ReinsuranceDeductible> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceDeductible> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceDeductible> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceDeductible> findByPerilCode(String perilCode) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDeductible> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceDeductible> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDeductible> findByContainerCount(int containerCount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceDeductible> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDeductible> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceDeductible> findByPerilCode2(String perilCode) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceDeductible> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceDeductible> findByCountryCode(String countryCode) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceDeductible> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDeductible> findByQuantity(int quantity) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceDeductible> findByCountryCode2(String countryCode) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceDeductible> findByCountryCode3(String countryCode) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceDeductible> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceDeductible> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceDeductible> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceDeductible> findByVesselName(String vesselName) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceDeductible> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceDeductible> findByDeductibleNo2(String deductibleNo) {
        String sql = "SELECT DEDUCTIBLE_NO, REINSURANCE_REF, PERIL_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_DEDUCTIBLE WHERE DEDUCTIBLE_NO = ?";
        return jdbc.query(sql, MAPPER, deductibleNo);
    }

}
