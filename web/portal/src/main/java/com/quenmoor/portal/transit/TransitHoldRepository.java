/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitHoldRepository - generated from the policy administration domain model; maintained by hand since 2011-11-23.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives transit hold once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2013-07-23
 */
@Repository
public class TransitHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitHold> MAPPER = (rs, row) -> {
        TransitHold entity = new TransitHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public TransitHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitHold> findByTreatyRef(String treatyRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitHold> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitHold> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitHold> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<TransitHold> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitHold> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitHold> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitHold> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitHold> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitHold> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitHold> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitHold> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitHold> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitHold> findByTransitRef(String transitRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<TransitHold> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitHold> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitHold> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitHold> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitHold> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitHold> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitHold> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitHold> findByVesselName(String vesselName) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitHold> findByTransitRef2(String transitRef) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitHold> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, TRANSIT_REF, SURVEYOR_REF, PORT_OF_DISCHARGE, CURRENCY_CODE FROM QNM.TRANSIT_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
