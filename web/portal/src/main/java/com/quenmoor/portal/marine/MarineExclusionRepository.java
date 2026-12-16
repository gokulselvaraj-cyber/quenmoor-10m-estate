/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExclusionRepository - generated from the policy administration domain model; maintained by hand since 2020-01-21.
 */
package com.quenmoor.portal.marine;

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
 * Component that validates marine exclusion for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2023-09-21
 */
@Repository
public class MarineExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineExclusion> MAPPER = (rs, row) -> {
        MarineExclusion entity = new MarineExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public MarineExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineExclusion> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExclusion> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByMarineRef(String marineRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExclusion> findByMarineRef2(String marineRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExclusion> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExclusion> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByMarineRef3(String marineRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExclusion> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<MarineExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<MarineExclusion> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExclusion> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineExclusion> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineExclusion> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineExclusion> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineExclusion> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<MarineExclusion> findByVesselName(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExclusion> findByMarineRef4(String marineRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExclusion> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineExclusion> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineExclusion> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineExclusion> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineExclusion> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineExclusion> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineExclusion> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineExclusion> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineExclusion> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExclusion> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineExclusion> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineExclusion> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineExclusion> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExclusion> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExclusion> findByLienFlag9(boolean lienFlag) {
        String sql = "SELECT EXCLUSION_NO, MARINE_REF, DEDUCTIBLE_AMOUNT, GROSS_AMOUNT, SURVEYOR_REF FROM QNM.MARINE_EXCLUSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
