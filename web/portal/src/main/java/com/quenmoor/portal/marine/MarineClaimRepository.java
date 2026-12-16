/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineClaimRepository - generated from the policy administration domain model; maintained by hand since 2002-02-12.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on marine claim after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2024-08-04
 */
@Repository
public class MarineClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineClaim> MAPPER = (rs, row) -> {
        MarineClaim entity = new MarineClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public MarineClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<MarineClaim> findByMarineRef(String marineRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineClaim> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineClaim> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineClaim> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineClaim> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<MarineClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<MarineClaim> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineClaim> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineClaim> findByInsuredName(String insuredName) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineClaim> findByContainerCount(int containerCount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineClaim> findByContainerCount2(int containerCount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineClaim> findByRemarks(String remarks) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineClaim> findByMarineRef2(String marineRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineClaim> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineClaim> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineClaim> findByRemarks2(String remarks) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineClaim> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineClaim> findByPriority(int priority) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineClaim> findByInsuredName2(String insuredName) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineClaim> findByPriority2(int priority) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineClaim> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineClaim> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineClaim> findByContainerCount3(int containerCount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineClaim> findByMarineRef3(String marineRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineClaim> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineClaim> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineClaim> findByMarineRef4(String marineRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineClaim> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineClaim> findByPriority3(int priority) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineClaim> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineClaim> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineClaim> findByPriority4(int priority) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineClaim> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineClaim> findByRemarks3(String remarks) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineClaim> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, MARINE_REF, REMARKS, CONTAINER_COUNT, CURRENCY_CODE FROM QNM.MARINE_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
