/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCessionRepository - generated from the policy administration domain model; maintained by hand since 2021-10-16.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags offshore cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-11-19
 */
@Repository
public class OffshoreCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCession> MAPPER = (rs, row) -> {
        OffshoreCession entity = new OffshoreCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public OffshoreCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCession> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCession> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCession> findByVesselName(String vesselName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCession> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCession> findByVesselName2(String vesselName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCession> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCession> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCession> findByVesselName3(String vesselName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCession> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByCreatedBy(String createdBy) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreCession> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCession> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCession> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCession> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCession> findByInsuredName(String insuredName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCession> findByVesselName4(String vesselName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCession> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByInsuredName2(String insuredName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCession> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByCessionNo7(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findByInsuredName3(String insuredName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCession> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByVoyageRef9(String voyageRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCession> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByCessionNo8(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<OffshoreCession> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreCession> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCession> findByInsuredName4(String insuredName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCession> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCession> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCession> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCession> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshoreCession> findByInsuredName5(String insuredName) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCession> findByCessionNo9(String cessionNo) {
        String sql = "SELECT CESSION_NO, OFFSHORE_REF, VOYAGE_REF, SURVEYOR_REF, INSURED_NAME FROM QNM.OFFSHORE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

}
