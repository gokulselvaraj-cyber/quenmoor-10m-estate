/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePortRepository - generated from the policy administration domain model; maintained by hand since 1996-01-02.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves offshore port when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-03-13
 */
@Repository
public class OffshorePortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshorePort> MAPPER = (rs, row) -> {
        OffshorePort entity = new OffshorePort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public OffshorePortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshorePort> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshorePort> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshorePort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshorePort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<OffshorePort> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshorePort> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshorePort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<OffshorePort> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshorePort> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePort> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshorePort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<OffshorePort> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshorePort> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePort> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<OffshorePort> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PORT_NO, OFFSHORE_REF, BROKER_REF, SURVEYOR_REF, GROSS_AMOUNT FROM QNM.OFFSHORE_PORT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
