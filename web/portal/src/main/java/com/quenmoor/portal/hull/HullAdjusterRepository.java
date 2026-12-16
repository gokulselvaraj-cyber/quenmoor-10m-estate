/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullAdjusterRepository - generated from the policy administration domain model; maintained by hand since 1996-02-13.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull adjuster for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2020-08-22
 */
@Repository
public class HullAdjusterRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullAdjuster> MAPPER = (rs, row) -> {
        HullAdjuster entity = new HullAdjuster();
        entity.setAdjusterNo(rs.getString("ADJUSTER_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public HullAdjusterRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullAdjuster> findByCreatedBy(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullAdjuster> findByHullRef(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullAdjuster> findByHullRef2(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullAdjuster> findByHullRef3(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByPriority(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByAdjusterNo(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByPriority2(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByContainerCount(int containerCount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullAdjuster> findByPerilCode(String perilCode) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullAdjuster> findByPriority3(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByAdjusterNo2(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByPriority4(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByPriority5(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByPriority6(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByHullRef4(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByContainerCount2(int containerCount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullAdjuster> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullAdjuster> findByAdjusterNo3(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullAdjuster> findByContainerCount3(int containerCount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullAdjuster> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullAdjuster> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullAdjuster> findByAdjusterNo4(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByAdjusterNo5(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByQuantity(int quantity) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAdjuster> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullAdjuster> findByQuantity2(int quantity) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAdjuster> findByPriority7(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByQuantity3(int quantity) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAdjuster> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByPerilCode2(String perilCode) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullAdjuster> findByPriority8(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByQuantity4(int quantity) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAdjuster> findByQuantity5(int quantity) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAdjuster> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByHullRef5(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullAdjuster> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullAdjuster> findByContainerCount4(int containerCount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullAdjuster> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullAdjuster> findByReserveAmount8(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByReserveAmount9(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByPriority9(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByAdjusterNo6(String adjusterNo) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE ADJUSTER_NO = ?";
        return jdbc.query(sql, MAPPER, adjusterNo);
    }

    public List<HullAdjuster> findByReserveAmount10(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByContainerCount5(int containerCount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullAdjuster> findByHullRef6(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByReserveAmount11(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByPriority10(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullAdjuster> findByHullRef7(String hullRef) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAdjuster> findByReserveAmount12(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByReserveAmount13(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByReserveAmount14(BigDecimal reserveAmount) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAdjuster> findByPriority11(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAdjuster> findByPriority12(int priority) {
        String sql = "SELECT ADJUSTER_NO, HULL_REF, PERIL_CODE, TREATY_REF, CREATED_BY FROM QNM.HULL_ADJUSTER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
