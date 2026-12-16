/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAuditRepository - generated from the policy administration domain model; maintained by hand since 2025-11-04.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates project audit when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2016-11-26
 */
@Repository
public class ProjectAuditRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectAudit> MAPPER = (rs, row) -> {
        ProjectAudit entity = new ProjectAudit();
        entity.setAuditNo(rs.getString("AUDIT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public ProjectAuditRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectAudit> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectAudit> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectAudit> findByPerilCode(String perilCode) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectAudit> findByPerilCode2(String perilCode) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ProjectAudit> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectAudit> findByAuditNo(String auditNo) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<ProjectAudit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectAudit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectAudit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectAudit> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectAudit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAudit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectAudit> findByContactEmail(String contactEmail) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectAudit> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectAudit> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectAudit> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectAudit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAudit> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectAudit> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectAudit> findByAuditNo2(String auditNo) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE AUDIT_NO = ?";
        return jdbc.query(sql, MAPPER, auditNo);
    }

    public List<ProjectAudit> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT AUDIT_NO, PROJECT_REF, UPDATED_TS, GROSS_AMOUNT, EXPIRY_DATE FROM QNM.PROJECT_AUDIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
