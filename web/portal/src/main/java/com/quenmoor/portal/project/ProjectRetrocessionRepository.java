/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 2025-01-03.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses project retrocession after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-01-05
 */
@Repository
public class ProjectRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectRetrocession> MAPPER = (rs, row) -> {
        ProjectRetrocession entity = new ProjectRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public ProjectRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectRetrocession> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRetrocession> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRetrocession> findByContactEmail(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectRetrocession> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRetrocession> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRetrocession> findByVesselName(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectRetrocession> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectRetrocession> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectRetrocession> findByVesselName2(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByPriority(int priority) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRetrocession> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectRetrocession> findByVesselName3(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectRetrocession> findByPriority2(int priority) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRetrocession> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectRetrocession> findByVesselName4(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRetrocession> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectRetrocession> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectRetrocession> findByProjectRef(String projectRef) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRetrocession> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectRetrocession> findByPerilCode(String perilCode) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectRetrocession> findByPriority3(int priority) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<ProjectRetrocession> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectRetrocession> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectRetrocession> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRetrocession> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectRetrocession> findByVesselName5(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectRetrocession> findByVesselName6(String vesselName) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRetrocession> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectRetrocession> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectRetrocession> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectRetrocession> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<ProjectRetrocession> findByPriority4(int priority) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRetrocession> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectRetrocession> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectRetrocession> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectRetrocession> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectRetrocession> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT RETROCESSION_NO, PROJECT_REF, PERIL_CODE, RATE_PCT, CANCELLED_FLAG FROM QNM.PROJECT_RETROCESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
