/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectManifestRepository - generated from the policy administration domain model; maintained by hand since 2019-07-21.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses project manifest after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2011-09-14
 */
@Repository
public class ProjectManifestRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectManifest> MAPPER = (rs, row) -> {
        ProjectManifest entity = new ProjectManifest();
        entity.setManifestNo(rs.getString("MANIFEST_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public ProjectManifestRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectManifest> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectManifest> findByVoyageRef(String voyageRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectManifest> findByLineCount(int lineCount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectManifest> findByQuantity(int quantity) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectManifest> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectManifest> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByCountryCode(String countryCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectManifest> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectManifest> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectManifest> findByManifestNo(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ProjectManifest> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectManifest> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findByQuantity2(int quantity) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectManifest> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectManifest> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectManifest> findByInsuredName(String insuredName) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectManifest> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectManifest> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectManifest> findByManifestNo2(String manifestNo) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE MANIFEST_NO = ?";
        return jdbc.query(sql, MAPPER, manifestNo);
    }

    public List<ProjectManifest> findByCountryCode2(String countryCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectManifest> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectManifest> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectManifest> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectManifest> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectManifest> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectManifest> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectManifest> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByQuantity3(int quantity) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectManifest> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectManifest> findByCountryCode3(String countryCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectManifest> findByLineCount2(int lineCount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectManifest> findByCountryCode4(String countryCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectManifest> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectManifest> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectManifest> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ProjectManifest> findByQuantity4(int quantity) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectManifest> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectManifest> findByCountryCode5(String countryCode) {
        String sql = "SELECT MANIFEST_NO, PROJECT_REF, INSURED_NAME, SURVEYOR_REF, TAX_AMOUNT FROM QNM.PROJECT_MANIFEST WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
