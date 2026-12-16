/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCoverageRepository - generated from the policy administration domain model; maintained by hand since 2007-04-13.
 */
package com.quenmoor.claims.fleet;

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
 * Component that re-rates fleet coverage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2022-11-19
 */
@Repository
public class FleetCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCoverage> MAPPER = (rs, row) -> {
        FleetCoverage entity = new FleetCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public FleetCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCoverage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCoverage> findByInsuredName(String insuredName) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCoverage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCoverage> findByContactEmail(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCoverage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetCoverage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCoverage> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCoverage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCoverage> findByRemarks(String remarks) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCoverage> findByFleetRef(String fleetRef) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCoverage> findByInsuredName2(String insuredName) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCoverage> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<FleetCoverage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCoverage> findByRemarks2(String remarks) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCoverage> findByPriority(int priority) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetCoverage> findByRemarks3(String remarks) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetCoverage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetCoverage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT COVERAGE_NO, FLEET_REF, LIEN_FLAG, SETTLEMENT_DATE, PORT_OF_LOADING FROM QNM.FLEET_COVERAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
