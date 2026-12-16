/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullVoyageRepository - generated from the policy administration domain model; maintained by hand since 2016-10-27.
 */
package com.quenmoor.claims.hull;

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
 * Component that posts hull voyage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-06-01
 */
@Repository
public class HullVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullVoyage> MAPPER = (rs, row) -> {
        HullVoyage entity = new HullVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public HullVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullVoyage> findByHullRef(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullVoyage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullVoyage> findByHullRef2(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullVoyage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullVoyage> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullVoyage> findByInsuredName(String insuredName) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<HullVoyage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullVoyage> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullVoyage> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullVoyage> findByHullRef3(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<HullVoyage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullVoyage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullVoyage> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullVoyage> findByVoyageNo3(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<HullVoyage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullVoyage> findByInsuredName2(String insuredName) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullVoyage> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullVoyage> findByHullRef4(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullVoyage> findByVoyageNo4(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<HullVoyage> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullVoyage> findByVoyageNo5(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<HullVoyage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullVoyage> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullVoyage> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<HullVoyage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullVoyage> findByInsuredName3(String insuredName) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullVoyage> findByInsuredName4(String insuredName) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullVoyage> findByInsuredName5(String insuredName) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullVoyage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullVoyage> findByContactEmail(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullVoyage> findByHullRef5(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullVoyage> findByHullRef6(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullVoyage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullVoyage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullVoyage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullVoyage> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullVoyage> findByHullRef7(String hullRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullVoyage> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullVoyage> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT VOYAGE_NO, HULL_REF, SUM_INSURED, UPDATED_TS, EFFECTIVE_DATE FROM QNM.HULL_VOYAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
