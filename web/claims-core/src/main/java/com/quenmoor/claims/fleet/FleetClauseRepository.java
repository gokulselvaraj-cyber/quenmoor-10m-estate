/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetClauseRepository - generated from the policy administration domain model; maintained by hand since 2006-06-05.
 */
package com.quenmoor.claims.fleet;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts fleet clause for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2001-08-20
 */
@Repository
public class FleetClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetClause> MAPPER = (rs, row) -> {
        FleetClause entity = new FleetClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public FleetClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<FleetClause> findByVesselName(String vesselName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetClause> findByStatusCode(String statusCode) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetClause> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetClause> findByFleetRef(String fleetRef) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<FleetClause> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetClause> findByClauseNo3(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<FleetClause> findByVesselName2(String vesselName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetClause> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetClause> findByInsuredName(String insuredName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetClause> findByInsuredName2(String insuredName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetClause> findByVesselName3(String vesselName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetClause> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetClause> findByQuantity(int quantity) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetClause> findByInsuredName3(String insuredName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetClause> findByInsuredName4(String insuredName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetClause> findByLineCount(int lineCount) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetClause> findByVesselName4(String vesselName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetClause> findByClauseNo4(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<FleetClause> findByVesselName5(String vesselName) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetClause> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetClause> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetClause> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetClause> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CLAUSE_NO, FLEET_REF, CURRENCY_CODE, INSURED_NAME, QUANTITY FROM QNM.FLEET_CLAUSE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

}
