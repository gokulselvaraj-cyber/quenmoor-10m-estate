/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReserveRepository - generated from the policy administration domain model; maintained by hand since 2024-07-17.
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
 * Component that validates hull reserve for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2000-10-15
 */
@Repository
public class HullReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullReserve> MAPPER = (rs, row) -> {
        HullReserve entity = new HullReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullReserve> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByRemarks(String remarks) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullReserve> findByVesselName(String vesselName) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<HullReserve> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByStatusCode(String statusCode) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReserve> findByPriority(int priority) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullReserve> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByRemarks2(String remarks) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullReserve> findByPriority2(int priority) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullReserve> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullReserve> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByStatusCode2(String statusCode) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReserve> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullReserve> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByPriority3(int priority) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullReserve> findByStatusCode3(String statusCode) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReserve> findByVesselName2(String vesselName) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullReserve> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByPriority4(int priority) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullReserve> findByHullRef(String hullRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReserve> findByRemarks3(String remarks) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullReserve> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullReserve> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullReserve> findByPriority5(int priority) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullReserve> findByVesselName3(String vesselName) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullReserve> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullReserve> findByStatusCode4(String statusCode) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullReserve> findByHullRef2(String hullRef) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullReserve> findByRemarks4(String remarks) {
        String sql = "SELECT RESERVE_NO, HULL_REF, TREATY_REF, PORT_OF_DISCHARGE, VESSEL_NAME FROM QNM.HULL_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
