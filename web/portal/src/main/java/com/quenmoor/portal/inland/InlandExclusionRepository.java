/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandExclusionRepository - generated from the policy administration domain model; maintained by hand since 2021-04-06.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts inland exclusion so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2016-09-07
 */
@Repository
public class InlandExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandExclusion> MAPPER = (rs, row) -> {
        InlandExclusion entity = new InlandExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public InlandExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandExclusion> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findByInlandRef(String inlandRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExclusion> findByInlandRef2(String inlandRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExclusion> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandExclusion> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandExclusion> findByCountryCode(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandExclusion> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByInlandRef3(String inlandRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExclusion> findByCountryCode2(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByStatusCode(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandExclusion> findByPriority(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findByCountryCode3(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findByPriority2(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandExclusion> findByPriority3(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByPriority4(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findByCountryCode4(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findByExclusionNo4(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findByCountryCode5(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findByExclusionNo5(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByExclusionNo6(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<InlandExclusion> findByCountryCode6(String countryCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandExclusion> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandExclusion> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByPriority5(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findByInlandRef4(String inlandRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExclusion> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandExclusion> findByPriority6(int priority) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandExclusion> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandExclusion> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<InlandExclusion> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandExclusion> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByBrokerRef10(String brokerRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExclusion> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<InlandExclusion> findByInlandRef5(String inlandRef) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExclusion> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandExclusion> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, INLAND_REF, SURVEYOR_REF, PRIORITY, CURRENCY_CODE FROM QNM.INLAND_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
