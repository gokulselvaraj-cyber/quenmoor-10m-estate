/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPolicyRepository - generated from the policy administration domain model; maintained by hand since 1994-06-10.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles transit policy for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-03-13
 */
@Repository
public class TransitPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitPolicy> MAPPER = (rs, row) -> {
        TransitPolicy entity = new TransitPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public TransitPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitPolicy> findByCountryCode(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitPolicy> findByVesselName(String vesselName) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitPolicy> findByCountryCode2(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByStatusCode(String statusCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<TransitPolicy> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findByVesselName2(String vesselName) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitPolicy> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitPolicy> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitPolicy> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPolicy> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPolicy> findByVoyageRef(String voyageRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPolicy> findByCountryCode3(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByVesselName3(String vesselName) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitPolicy> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByCreatedBy(String createdBy) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPolicy> findByTransitRef(String transitRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPolicy> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitPolicy> findByCountryCode4(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findByPolicyNo2(String policyNo) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<TransitPolicy> findByTransitRef2(String transitRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPolicy> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPolicy> findByStatusCode2(String statusCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPolicy> findByVesselName4(String vesselName) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitPolicy> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPolicy> findByCreatedBy2(String createdBy) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPolicy> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByTransitRef3(String transitRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPolicy> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPolicy> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPolicy> findByCountryCode5(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPolicy> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPolicy> findByCountryCode6(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitPolicy> findByPolicyNo3(String policyNo) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<TransitPolicy> findByCountryCode7(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByStatusCode3(String statusCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitPolicy> findByVesselName5(String vesselName) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<TransitPolicy> findByCountryCode8(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPolicy> findByPolicyNo4(String policyNo) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<TransitPolicy> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPolicy> findByTransitRef4(String transitRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPolicy> findByCreatedBy3(String createdBy) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitPolicy> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitPolicy> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitPolicy> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitPolicy> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPolicy> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPolicy> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitPolicy> findByCountryCode9(String countryCode) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitPolicy> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT POLICY_NO, TRANSIT_REF, SURVEYOR_REF, COUNTRY_CODE, RATE_PCT FROM QNM.TRANSIT_POLICY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
