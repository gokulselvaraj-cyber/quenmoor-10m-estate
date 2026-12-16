/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineStatementRepository - generated from the policy administration domain model; maintained by hand since 2001-04-08.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on marine statement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2025-01-11
 */
@Repository
public class MarineStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineStatement> MAPPER = (rs, row) -> {
        MarineStatement entity = new MarineStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public MarineStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineStatement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineStatement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineStatement> findByContainerCount(int containerCount) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineStatement> findByVesselName(String vesselName) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineStatement> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineStatement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<MarineStatement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineStatement> findByContactEmail(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineStatement> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineStatement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineStatement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineStatement> findByVesselName2(String vesselName) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineStatement> findByContactEmail3(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineStatement> findByVesselName3(String vesselName) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineStatement> findByStatusCode(String statusCode) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<MarineStatement> findByMarineRef(String marineRef) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineStatement> findByStatusCode2(String statusCode) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineStatement> findByContactEmail4(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineStatement> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineStatement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineStatement> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineStatement> findByContainerCount2(int containerCount) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineStatement> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineStatement> findByVesselName4(String vesselName) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineStatement> findByContactEmail5(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, MARINE_REF, RESERVE_AMOUNT, VESSEL_NAME, SURVEYOR_REF FROM QNM.MARINE_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
