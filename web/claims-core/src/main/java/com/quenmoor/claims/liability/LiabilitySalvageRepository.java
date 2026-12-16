/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySalvageRepository - generated from the policy administration domain model; maintained by hand since 2009-11-03.
 */
package com.quenmoor.claims.liability;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts liability salvage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2006-07-03
 */
@Repository
public class LiabilitySalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilitySalvage> MAPPER = (rs, row) -> {
        LiabilitySalvage entity = new LiabilitySalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public LiabilitySalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilitySalvage> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByPriority(int priority) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilitySalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySalvage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySalvage> findByVesselName(String vesselName) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilitySalvage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySalvage> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef8(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef9(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySalvage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySalvage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySalvage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySalvage> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findByVesselName2(String vesselName) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilitySalvage> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef10(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByVesselName3(String vesselName) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilitySalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByLiabilityRef11(String liabilityRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySalvage> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilitySalvage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySalvage> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySalvage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilitySalvage> findBySalvageNo6(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<LiabilitySalvage> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySalvage> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilitySalvage> findBySalvageNo7(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, LIABILITY_REF, PRIORITY, VESSEL_NAME, CURRENCY_CODE FROM QNM.LIABILITY_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

}
