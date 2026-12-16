/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSlipRepository - generated from the policy administration domain model; maintained by hand since 2025-06-08.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads project slip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1998-03-08
 */
@Repository
public class ProjectSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectSlip> MAPPER = (rs, row) -> {
        ProjectSlip entity = new ProjectSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ProjectSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectSlip> findByProjectRef(String projectRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSlip> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSlip> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSlip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectSlip> findByContainerCount(int containerCount) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectSlip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectSlip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSlip> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ProjectSlip> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSlip> findByInsuredName(String insuredName) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSlip> findByProjectRef2(String projectRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSlip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ProjectSlip> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSlip> findByInsuredName2(String insuredName) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSlip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectSlip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ProjectSlip> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSlip> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSlip> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSlip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSlip> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectSlip> findByInsuredName3(String insuredName) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSlip> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSlip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectSlip> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSlip> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSlip> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSlip> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSlip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectSlip> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectSlip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectSlip> findByProjectRef3(String projectRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSlip> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSlip> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ProjectSlip> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SLIP_NO, PROJECT_REF, CURRENCY_CODE, NET_AMOUNT, CONTAINER_COUNT FROM QNM.PROJECT_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
