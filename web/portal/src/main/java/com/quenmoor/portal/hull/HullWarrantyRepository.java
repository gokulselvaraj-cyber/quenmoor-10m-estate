/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullWarrantyRepository - generated from the policy administration domain model; maintained by hand since 2025-01-19.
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
 * Component that validates hull warranty for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2011-12-16
 */
@Repository
public class HullWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullWarranty> MAPPER = (rs, row) -> {
        HullWarranty entity = new HullWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public HullWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullWarranty> findByContactEmail(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullWarranty> findByRemarks(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByContactEmail2(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullWarranty> findByHullRef(String hullRef) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullWarranty> findByInsuredName(String insuredName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullWarranty> findByRemarks2(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByRemarks3(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByContainerCount(int containerCount) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullWarranty> findByInsuredName2(String insuredName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullWarranty> findByContainerCount2(int containerCount) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullWarranty> findByRemarks4(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByInsuredName3(String insuredName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullWarranty> findByVesselName(String vesselName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullWarranty> findByHullRef2(String hullRef) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullWarranty> findByStatusCode(String statusCode) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullWarranty> findByInsuredName4(String insuredName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullWarranty> findByPriority(int priority) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullWarranty> findByPriority2(int priority) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullWarranty> findByContainerCount3(int containerCount) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullWarranty> findByVesselName2(String vesselName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullWarranty> findByContactEmail3(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<HullWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<HullWarranty> findByRemarks5(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByRemarks6(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullWarranty> findByInsuredName5(String insuredName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullWarranty> findByStatusCode2(String statusCode) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullWarranty> findByPriority3(int priority) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullWarranty> findByContainerCount4(int containerCount) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullWarranty> findByVesselName3(String vesselName) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullWarranty> findByRemarks7(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullWarranty> findByPriority4(int priority) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullWarranty> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullWarranty> findByRemarks8(String remarks) {
        String sql = "SELECT WARRANTY_NO, HULL_REF, RATE_PCT, STATUS_CODE, PRIORITY FROM QNM.HULL_WARRANTY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
