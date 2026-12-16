/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2009-11-08.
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
 * Component that approves project reconciliation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2021-04-21
 */
@Repository
public class ProjectReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectReconciliation> MAPPER = (rs, row) -> {
        ProjectReconciliation entity = new ProjectReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public ProjectReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectReconciliation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectReconciliation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectReconciliation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectReconciliation> findByRemarks(String remarks) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectReconciliation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectReconciliation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<ProjectReconciliation> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectReconciliation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectReconciliation> findByStatusCode(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReconciliation> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectReconciliation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectReconciliation> findByStatusCode2(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReconciliation> findByCountryCode(String countryCode) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectReconciliation> findByProjectRef(String projectRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectReconciliation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<ProjectReconciliation> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectReconciliation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectReconciliation> findByStatusCode3(String statusCode) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectReconciliation> findByCountryCode2(String countryCode) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectReconciliation> findByProjectRef2(String projectRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectReconciliation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectReconciliation> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectReconciliation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectReconciliation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectReconciliation> findByContainerCount(int containerCount) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectReconciliation> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT RECONCILIATION_NO, PROJECT_REF, STATUS_CODE, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT FROM QNM.PROJECT_RECONCILIATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
