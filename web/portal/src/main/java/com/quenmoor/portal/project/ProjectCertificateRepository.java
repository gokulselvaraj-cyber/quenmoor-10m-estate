/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCertificateRepository - generated from the policy administration domain model; maintained by hand since 2006-08-10.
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
 * Component that validates project certificate when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1995-06-06
 */
@Repository
public class ProjectCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectCertificate> MAPPER = (rs, row) -> {
        ProjectCertificate entity = new ProjectCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public ProjectCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ProjectCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByCargoClass(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCertificate> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectCertificate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectCertificate> findByProjectRef(String projectRef) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ProjectCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectCertificate> findByCountryCode(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectCertificate> findByPriority3(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCertificate> findByCountryCode2(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCertificate> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCertificate> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCertificate> findByProjectRef2(String projectRef) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ProjectCertificate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectCertificate> findByProjectRef3(String projectRef) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCertificate> findByPriority4(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByCertificateNo4(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ProjectCertificate> findByPriority5(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByContainerCount(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectCertificate> findByCertificateNo5(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ProjectCertificate> findByPriority6(int priority) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectCertificate> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectCertificate> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ProjectCertificate> findByProjectRef4(String projectRef) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectCertificate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectCertificate> findByCountryCode3(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectCertificate> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCertificate> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectCertificate> findByProjectRef5(String projectRef) {
        String sql = "SELECT CERTIFICATE_NO, PROJECT_REF, UPDATED_TS, PORT_OF_LOADING, PRIORITY FROM QNM.PROJECT_CERTIFICATE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

}
