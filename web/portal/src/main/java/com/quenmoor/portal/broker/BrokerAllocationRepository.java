/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAllocationRepository - generated from the policy administration domain model; maintained by hand since 2005-01-05.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives broker allocation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2005-03-18
 */
@Repository
public class BrokerAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerAllocation> MAPPER = (rs, row) -> {
        BrokerAllocation entity = new BrokerAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public BrokerAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerAllocation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAllocation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAllocation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAllocation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAllocation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerAllocation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerAllocation> findByCreatedBy(String createdBy) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerAllocation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerAllocation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerAllocation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerAllocation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerAllocation> findByPriority(int priority) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerAllocation> findByPriority2(int priority) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerAllocation> findByPriority3(int priority) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerAllocation> findByContainerCount(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<BrokerAllocation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAllocation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<BrokerAllocation> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAllocation> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerAllocation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerAllocation> findByAllocationNo3(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<BrokerAllocation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerAllocation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerAllocation> findByContainerCount3(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerAllocation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, BROKER_REF, GROSS_WEIGHT_KG, SURVEYOR_REF, NET_AMOUNT FROM QNM.BROKER_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
