/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2020-07-14.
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
 * Component that reconciles project surveyor when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2004-04-03
 */
@Repository
public class ProjectSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectSurveyor> MAPPER = (rs, row) -> {
        ProjectSurveyor entity = new ProjectSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public ProjectSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectSurveyor> findByProjectRef(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectSurveyor> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectSurveyor> findByProjectRef2(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByCreatedBy(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectSurveyor> findByInsuredName(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSurveyor> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectSurveyor> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectSurveyor> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectSurveyor> findByInsuredName2(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSurveyor> findByProjectRef3(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectSurveyor> findByProjectRef4(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ProjectSurveyor> findByInsuredName3(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSurveyor> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectSurveyor> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectSurveyor> findByQuantity(int quantity) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectSurveyor> findByQuantity2(int quantity) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectSurveyor> findByProjectRef5(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectSurveyor> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectSurveyor> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByProjectRef6(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectSurveyor> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ProjectSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ProjectSurveyor> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findByCreatedBy4(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectSurveyor> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ProjectSurveyor> findByInsuredName4(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectSurveyor> findByQuantity3(int quantity) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectSurveyor> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectSurveyor> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByProjectRef7(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findByProjectRef8(String projectRef) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ProjectSurveyor> findBySurveyorNo4(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<ProjectSurveyor> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ProjectSurveyor> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectSurveyor> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectSurveyor> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, PROJECT_REF, RESERVE_AMOUNT, EXPIRY_DATE, INSURED_NAME FROM QNM.PROJECT_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
