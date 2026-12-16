/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectClaimRepository - generated from the policy administration domain model; maintained by hand since 2017-05-01.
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
 * Component that enriches project claim before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-12-25
 */
@Repository
public class ProjectClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectClaim> MAPPER = (rs, row) -> {
        ProjectClaim entity = new ProjectClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public ProjectClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectClaim> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectClaim> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectClaim> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectClaim> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectClaim> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectClaim> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectClaim> findByCountryCode(String countryCode) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectClaim> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectClaim> findByStatusCode(String statusCode) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ProjectClaim> findByContactEmail(String contactEmail) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectClaim> findByVesselName(String vesselName) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ProjectClaim> findByVesselName2(String vesselName) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectClaim> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ProjectClaim> findByCountryCode2(String countryCode) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectClaim> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectClaim> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectClaim> findByClaimNo4(String claimNo) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<ProjectClaim> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectClaim> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectClaim> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectClaim> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectClaim> findByStatusCode2(String statusCode) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectClaim> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectClaim> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectClaim> findByVesselName3(String vesselName) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectClaim> findByStatusCode3(String statusCode) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectClaim> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectClaim> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectClaim> findByProjectRef(String projectRef) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectClaim> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectClaim> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectClaim> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CLAIM_NO, PROJECT_REF, BROKER_REF, VESSEL_NAME, UPDATED_TS FROM QNM.PROJECT_CLAIM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
