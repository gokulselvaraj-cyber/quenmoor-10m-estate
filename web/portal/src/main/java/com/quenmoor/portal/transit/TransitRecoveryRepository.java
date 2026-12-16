/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRecoveryRepository - generated from the policy administration domain model; maintained by hand since 2002-01-07.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates transit recovery ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2017-11-16
 */
@Repository
public class TransitRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitRecovery> MAPPER = (rs, row) -> {
        TransitRecovery entity = new TransitRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public TransitRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitRecovery> findByQuantity(int quantity) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitRecovery> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRecovery> findByCountryCode(String countryCode) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<TransitRecovery> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findByLineCount(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByInsuredName(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByTransitRef(String transitRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRecovery> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByLineCount2(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByQuantity2(int quantity) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitRecovery> findByLineCount3(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findByTransitRef2(String transitRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRecovery> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRecovery> findByTransitRef3(String transitRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRecovery> findByContactEmail(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRecovery> findByQuantity3(int quantity) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitRecovery> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findByCountryCode2(String countryCode) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRecovery> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findByLineCount4(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByCountryCode3(String countryCode) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRecovery> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitRecovery> findByTransitRef4(String transitRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitRecovery> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRecovery> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRecovery> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRecovery> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRecovery> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitRecovery> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findByLineCount5(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByLineCount6(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitRecovery> findByCountryCode4(String countryCode) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitRecovery> findByInsuredName6(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findByRecoveryNo2(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<TransitRecovery> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRecovery> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitRecovery> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findByRecoveryNo3(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<TransitRecovery> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitRecovery> findBySurveyorRef8(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitRecovery> findByLineCount7(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitRecovery> findByInsuredName7(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByInsuredName8(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitRecovery> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitRecovery> findByInsuredName9(String insuredName) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitRecovery> findByContactEmail5(String contactEmail) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitRecovery> findByLineCount8(int lineCount) {
        String sql = "SELECT RECOVERY_NO, TRANSIT_REF, INSURED_NAME, BROKER_REF, CREATED_BY FROM QNM.TRANSIT_RECOVERY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
