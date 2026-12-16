/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullHoldRepository - generated from the policy administration domain model; maintained by hand since 2013-09-07.
 */
package com.quenmoor.portal.hull;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull hold for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2008-08-12
 */
@Repository
public class HullHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullHold> MAPPER = (rs, row) -> {
        HullHold entity = new HullHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public HullHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByLineCount3(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByHullRef(String hullRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullHold> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullHold> findByHullRef2(String hullRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullHold> findByContactEmail(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullHold> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullHold> findByStatusCode(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullHold> findByPriority(int priority) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<HullHold> findByHullRef3(String hullRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByLineCount4(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByStatusCode2(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByHullRef4(String hullRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullHold> findByContactEmail2(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullHold> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByContactEmail3(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByContactEmail4(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByPriority2(int priority) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullHold> findByStatusCode3(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByStatusCode4(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByStatusCode5(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByRemarks(String remarks) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullHold> findByContactEmail5(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByCreatedBy(String createdBy) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullHold> findByContactEmail6(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByStatusCode6(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByPerilCode(String perilCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullHold> findByStatusCode7(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByLineCount5(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullHold> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<HullHold> findByContactEmail7(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByLineCount6(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByPriority3(int priority) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullHold> findByHoldNo3(String holdNo) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<HullHold> findByContactEmail8(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByPerilCode2(String perilCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullHold> findByLineCount7(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByStatusCode8(String statusCode) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullHold> findByContactEmail9(String contactEmail) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullHold> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullHold> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullHold> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullHold> findByLineCount8(int lineCount) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullHold> findByCreatedBy2(String createdBy) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullHold> findByCreatedBy3(String createdBy) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullHold> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT HOLD_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, REMARKS FROM QNM.HULL_HOLD WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
