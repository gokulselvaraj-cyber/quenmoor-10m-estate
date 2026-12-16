/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExcessRepository - generated from the policy administration domain model; maintained by hand since 2024-03-13.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles liability excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2023-04-03
 */
@Repository
public class LiabilityExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityExcess> MAPPER = (rs, row) -> {
        LiabilityExcess entity = new LiabilityExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public LiabilityExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityExcess> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityExcess> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityExcess> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityExcess> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityExcess> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityExcess> findByQuantity(int quantity) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityExcess> findByQuantity2(int quantity) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityExcess> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExcess> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityExcess> findByStatusCode(String statusCode) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExcess> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<LiabilityExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityExcess> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExcess> findByPriority3(int priority) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityExcess> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityExcess> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityExcess> findByStatusCode3(String statusCode) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExcess> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityExcess> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityExcess> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityExcess> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityExcess> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExcess> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityExcess> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityExcess> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityExcess> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityExcess> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityExcess> findByVoyageRef(String voyageRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityExcess> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityExcess> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityExcess> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityExcess> findByPriority4(int priority) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityExcess> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXCESS_NO, LIABILITY_REF, VOYAGE_REF, SURVEYOR_REF, STATUS_CODE FROM QNM.LIABILITY_EXCESS WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
