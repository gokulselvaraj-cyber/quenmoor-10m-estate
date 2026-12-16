/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPremiumRepository - generated from the policy administration domain model; maintained by hand since 2001-08-27.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives hull premium before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2022-01-14
 */
@Repository
public class HullPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullPremium> MAPPER = (rs, row) -> {
        HullPremium entity = new HullPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public HullPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullPremium> findByInsuredName(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<HullPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<HullPremium> findByContactEmail(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<HullPremium> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findByRemarks(String remarks) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullPremium> findByInsuredName2(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPremium> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullPremium> findByInsuredName3(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findByStatusCode(String statusCode) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullPremium> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPremium> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullPremium> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPremium> findByRemarks2(String remarks) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPremium> findByHullRef(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByContactEmail4(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findByPriority(int priority) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPremium> findByHullRef2(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByPremiumNo4(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<HullPremium> findByPriority2(int priority) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPremium> findByContactEmail5(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findByInsuredName4(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findByPriority3(int priority) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPremium> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullPremium> findByHullRef3(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByPremiumNo5(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<HullPremium> findByInsuredName5(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullPremium> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPremium> findByQuantity(int quantity) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullPremium> findByHullRef4(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullPremium> findByInsuredName6(String insuredName) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullPremium> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPremium> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullPremium> findByPriority4(int priority) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPremium> findByHullRef5(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByStatusCode2(String statusCode) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullPremium> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullPremium> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullPremium> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullPremium> findByQuantity2(int quantity) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullPremium> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPremium> findByContactEmail6(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullPremium> findByQuantity3(int quantity) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullPremium> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullPremium> findByHullRef6(String hullRef) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPremium> findByPremiumNo6(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, HULL_REF, SURVEYOR_REF, CONTACT_EMAIL, REMARKS FROM QNM.HULL_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

}
