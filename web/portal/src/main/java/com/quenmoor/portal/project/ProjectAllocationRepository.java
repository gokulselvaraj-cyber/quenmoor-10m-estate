/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAllocationRepository - generated from the policy administration domain model; maintained by hand since 1998-06-03.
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
 * Component that extracts project allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2019-07-28
 */
@Repository
public class ProjectAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectAllocation> MAPPER = (rs, row) -> {
        ProjectAllocation entity = new ProjectAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ProjectAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectAllocation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectAllocation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectAllocation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectAllocation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectAllocation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectAllocation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectAllocation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectAllocation> findByLineCount(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectAllocation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectAllocation> findByProjectRef(String projectRef) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectAllocation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectAllocation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectAllocation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectAllocation> findByInsuredName(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectAllocation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, PROJECT_REF, UPDATED_TS, LIEN_FLAG, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

}
