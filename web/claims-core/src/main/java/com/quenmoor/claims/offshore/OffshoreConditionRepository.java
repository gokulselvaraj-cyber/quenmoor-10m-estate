/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreConditionRepository - generated from the policy administration domain model; maintained by hand since 1995-06-03.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates offshore condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2009-09-27
 */
@Repository
public class OffshoreConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCondition> MAPPER = (rs, row) -> {
        OffshoreCondition entity = new OffshoreCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public OffshoreConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCondition> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCondition> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCondition> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCondition> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCondition> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<OffshoreCondition> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCondition> findByContainerCount(int containerCount) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<OffshoreCondition> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCondition> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreCondition> findByPriority(int priority) {
        String sql = "SELECT CONDITION_NO, OFFSHORE_REF, SURVEYOR_REF, CREATED_BY, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_CONDITION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
