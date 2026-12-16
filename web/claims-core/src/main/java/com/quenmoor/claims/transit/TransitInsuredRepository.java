/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredRepository - generated from the policy administration domain model; maintained by hand since 2014-06-18.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates transit insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2007-07-06
 */
@Repository
public class TransitInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitInsured> MAPPER = (rs, row) -> {
        TransitInsured entity = new TransitInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public TransitInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitInsured> findByTransitRef(String transitRef) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInsured> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<TransitInsured> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitInsured> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitInsured> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInsured> findByCountryCode(String countryCode) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitInsured> findByTransitRef2(String transitRef) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInsured> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitInsured> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitInsured> findByCountryCode2(String countryCode) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitInsured> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitInsured> findByTransitRef3(String transitRef) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInsured> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitInsured> findByCountryCode3(String countryCode) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitInsured> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitInsured> findByCountryCode4(String countryCode) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitInsured> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitInsured> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitInsured> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, TRANSIT_REF, REMARKS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.TRANSIT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

}
