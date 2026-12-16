/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2015-04-24.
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
 * Component that validates project recovery for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2006-09-10
 */
@Repository
public class ProjectRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectRecovery> MAPPER = (rs, row) -> {
        ProjectRecovery entity = new ProjectRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public ProjectRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ProjectRecovery> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectRecovery> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectRecovery> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectRecovery> findByVesselName(String vesselName) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRecovery> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRecovery> findByPriority(int priority) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRecovery> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectRecovery> findByProjectRef(String projectRef) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRecovery> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectRecovery> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRecovery> findByCargoClass(String cargoClass) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectRecovery> findByProjectRef2(String projectRef) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectRecovery> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectRecovery> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRecovery> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectRecovery> findByPriority2(int priority) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectRecovery> findByVesselName2(String vesselName) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectRecovery> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectRecovery> findByContainerCount(int containerCount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRecovery> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectRecovery> findByContainerCount2(int containerCount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ProjectRecovery> findByContainerCount3(int containerCount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectRecovery> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectRecovery> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectRecovery> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectRecovery> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<ProjectRecovery> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, APPROVED_FLAG FROM QNM.PROJECT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
