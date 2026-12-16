/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExcessRepository - generated from the policy administration domain model; maintained by hand since 2023-12-28.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags fleet excess once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1995-05-13
 */
@Repository
public class FleetExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetExcess> MAPPER = (rs, row) -> {
        FleetExcess entity = new FleetExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public FleetExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetExcess> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetExcess> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetExcess> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<FleetExcess> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetExcess> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetExcess> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<FleetExcess> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetExcess> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<FleetExcess> findByFleetRef(String fleetRef) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetExcess> findByPriority3(int priority) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetExcess> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetExcess> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetExcess> findByContactEmail4(String contactEmail) {
        String sql = "SELECT EXCESS_NO, FLEET_REF, BROKER_REF, APPROVED_FLAG, RATE_PCT FROM QNM.FLEET_EXCESS WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
