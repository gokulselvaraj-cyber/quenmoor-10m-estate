/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2001-04-13.
 */
package com.quenmoor.portal.fleet;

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
 * Component that posts fleet endorsement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2019-04-16
 */
@Repository
public class FleetEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetEndorsement> MAPPER = (rs, row) -> {
        FleetEndorsement entity = new FleetEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public FleetEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetEndorsement> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetEndorsement> findByFleetRef(String fleetRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetEndorsement> findByFleetRef2(String fleetRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetEndorsement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetEndorsement> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetEndorsement> findByFleetRef3(String fleetRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetEndorsement> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetEndorsement> findByStatusCode(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetEndorsement> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetEndorsement> findByCargoClass(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetEndorsement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<FleetEndorsement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetEndorsement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetEndorsement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetEndorsement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetEndorsement> findByStatusCode2(String statusCode) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<FleetEndorsement> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetEndorsement> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetEndorsement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetEndorsement> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetEndorsement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetEndorsement> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetEndorsement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetEndorsement> findByPriority(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetEndorsement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetEndorsement> findByPriority2(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetEndorsement> findByPriority3(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetEndorsement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetEndorsement> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetEndorsement> findByFleetRef4(String fleetRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetEndorsement> findByPriority4(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetEndorsement> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetEndorsement> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<FleetEndorsement> findByPriority5(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetEndorsement> findByCountryCode(String countryCode) {
        String sql = "SELECT ENDORSEMENT_NO, FLEET_REF, SURVEYOR_REF, CARGO_CLASS, PRIORITY FROM QNM.FLEET_ENDORSEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
