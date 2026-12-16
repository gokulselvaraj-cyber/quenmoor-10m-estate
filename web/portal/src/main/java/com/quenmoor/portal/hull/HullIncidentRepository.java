/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullIncidentRepository - generated from the policy administration domain model; maintained by hand since 2012-07-06.
 */
package com.quenmoor.portal.hull;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses hull incident for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2022-04-07
 */
@Repository
public class HullIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullIncident> MAPPER = (rs, row) -> {
        HullIncident entity = new HullIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullIncident> findByRemarks(String remarks) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullIncident> findByCargoClass(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullIncident> findByHullRef(String hullRef) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullIncident> findByPerilCode(String perilCode) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullIncident> findByRemarks2(String remarks) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullIncident> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<HullIncident> findByPerilCode2(String perilCode) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullIncident> findByCreatedBy(String createdBy) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullIncident> findByPriority(int priority) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullIncident> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullIncident> findByPriority2(int priority) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullIncident> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullIncident> findByHullRef2(String hullRef) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullIncident> findByHullRef3(String hullRef) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullIncident> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, HULL_REF, CARGO_CLASS, CREATED_BY, TREATY_REF FROM QNM.HULL_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
