/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExclusionRepository - generated from the policy administration domain model; maintained by hand since 2003-09-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads fleet exclusion after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2009-05-26
 */
@Repository
public class FleetExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetExclusion> MAPPER = (rs, row) -> {
        FleetExclusion entity = new FleetExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public FleetExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetExclusion> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetExclusion> findByContainerCount(int containerCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetExclusion> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetExclusion> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetExclusion> findByStatusCode(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetExclusion> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetExclusion> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetExclusion> findByVesselName(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetExclusion> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetExclusion> findByFleetRef(String fleetRef) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetExclusion> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetExclusion> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetExclusion> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<FleetExclusion> findByLineCount(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetExclusion> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetExclusion> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetExclusion> findByLineCount2(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetExclusion> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetExclusion> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<FleetExclusion> findByVesselName3(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetExclusion> findByLineCount3(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<FleetExclusion> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetExclusion> findByLineCount4(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetExclusion> findByCreatedBy3(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetExclusion> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<FleetExclusion> findByLineCount5(int lineCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetExclusion> findByVesselName4(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetExclusion> findByVesselName5(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetExclusion> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetExclusion> findByContainerCount3(int containerCount) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetExclusion> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT EXCLUSION_NO, FLEET_REF, CANCELLED_FLAG, STATUS_CODE, LIEN_FLAG FROM QNM.FLEET_EXCLUSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
