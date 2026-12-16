/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSalvageRepository - generated from the policy administration domain model; maintained by hand since 1994-01-03.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates project salvage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-04-20
 */
@Repository
public class ProjectSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectSalvage> MAPPER = (rs, row) -> {
        ProjectSalvage entity = new ProjectSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public ProjectSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectSalvage> findByStatusCode(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectSalvage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByContactEmail(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectSalvage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findByRemarks(String remarks) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectSalvage> findByStatusCode2(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSalvage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByProjectRef(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findByRemarks2(String remarks) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectSalvage> findByProjectRef2(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectSalvage> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByStatusCode3(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ProjectSalvage> findByProjectRef3(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByStatusCode4(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ProjectSalvage> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSalvage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectSalvage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectSalvage> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByProjectRef4(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectSalvage> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSalvage> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByRemarks3(String remarks) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectSalvage> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectSalvage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ProjectSalvage> findByContactEmail5(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectSalvage> findByProjectRef5(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findByProjectRef6(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ProjectSalvage> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ProjectSalvage> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSalvage> findByProjectRef7(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ProjectSalvage> findBySurveyorRef9(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectSalvage> findByStatusCode5(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findBySurveyorRef10(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByRemarks4(String remarks) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectSalvage> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectSalvage> findByProjectRef8(String projectRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectSalvage> findBySurveyorRef11(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectSalvage> findByStatusCode6(String statusCode) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ProjectSalvage> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectSalvage> findByContactEmail6(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, PROJECT_REF, SUM_INSURED, REMARKS, APPROVED_FLAG FROM QNM.PROJECT_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
