/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReserveRepository - generated from the policy administration domain model; maintained by hand since 2008-10-15.
 */
package com.quenmoor.portal.project;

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
 * Component that enriches project reserve for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2002-07-06
 */
@Repository
public class ProjectReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectReserve> MAPPER = (rs, row) -> {
        ProjectReserve entity = new ProjectReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public ProjectReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectReserve> findByContainerCount(int containerCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectReserve> findByQuantity(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<ProjectReserve> findByStatusCode(String statusCode) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReserve> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectReserve> findByQuantity2(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectReserve> findByProjectRef(String projectRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectReserve> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectReserve> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectReserve> findByQuantity3(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByStatusCode2(String statusCode) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReserve> findByLineCount(int lineCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectReserve> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectReserve> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<ProjectReserve> findByQuantity4(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectReserve> findByContainerCount2(int containerCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectReserve> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectReserve> findByContainerCount3(int containerCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectReserve> findByStatusCode3(String statusCode) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReserve> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectReserve> findByQuantity5(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByQuantity6(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectReserve> findByProjectRef2(String projectRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<ProjectReserve> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectReserve> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectReserve> findByProjectRef3(String projectRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectReserve> findByQuantity7(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByQuantity8(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByStatusCode4(String statusCode) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReserve> findByLineCount2(int lineCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<ProjectReserve> findByQuantity9(int quantity) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectReserve> findByLineCount3(int lineCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectReserve> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectReserve> findByLineCount4(int lineCount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectReserve> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectReserve> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectReserve> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectReserve> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectReserve> findByProjectRef4(String projectRef) {
        String sql = "SELECT RESERVE_NO, PROJECT_REF, CONTAINER_COUNT, CREATED_TS, GROSS_AMOUNT FROM QNM.PROJECT_RESERVE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

}
