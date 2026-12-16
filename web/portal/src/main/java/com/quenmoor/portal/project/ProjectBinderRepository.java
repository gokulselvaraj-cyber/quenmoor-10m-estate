/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectBinderRepository - generated from the policy administration domain model; maintained by hand since 2017-01-15.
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
 * Component that reports on project binder so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2024-01-03
 */
@Repository
public class ProjectBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectBinder> MAPPER = (rs, row) -> {
        ProjectBinder entity = new ProjectBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public ProjectBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectBinder> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByInsuredName(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByVesselName(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByProjectRef(String projectRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectBinder> findByVesselName2(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByVoyageRef(String voyageRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectBinder> findByVesselName3(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectBinder> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findByBinderNo2(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByCargoClass(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findByVesselName4(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByCargoClass2(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByInsuredName2(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByBinderNo3(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByCargoClass3(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByCargoClass4(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findByBinderNo4(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByInsuredName3(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByBinderNo5(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByProjectRef2(String projectRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectBinder> findByVesselName5(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findByCargoClass5(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByInsuredName4(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByBinderNo6(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByInsuredName5(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findByVesselName6(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findByCargoClass6(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectBinder> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectBinder> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectBinder> findByInsuredName6(String insuredName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectBinder> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectBinder> findByCargoClass7(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByProjectRef3(String projectRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectBinder> findByProjectRef4(String projectRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectBinder> findByVesselName7(String vesselName) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectBinder> findByCargoClass8(String cargoClass) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectBinder> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectBinder> findByProjectRef5(String projectRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectBinder> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findByBinderNo7(String binderNo) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<ProjectBinder> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectBinder> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectBinder> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectBinder> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectBinder> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT BINDER_NO, PROJECT_REF, INSURED_NAME, EFFECTIVE_DATE, VESSEL_NAME FROM QNM.PROJECT_BINDER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
