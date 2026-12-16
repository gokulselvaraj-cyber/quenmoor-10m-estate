/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCoverageRepository - generated from the policy administration domain model; maintained by hand since 2000-01-17.
 */
package com.quenmoor.claims.marine;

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
 * Component that recalculates marine coverage for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2003-12-08
 */
@Repository
public class MarineCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCoverage> MAPPER = (rs, row) -> {
        MarineCoverage entity = new MarineCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public MarineCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCoverage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCoverage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineCoverage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCoverage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCoverage> findByPriority(int priority) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCoverage> findByCoverageNo2(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByCoverageNo3(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByPriority2(int priority) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCoverage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCoverage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCoverage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCoverage> findByCoverageNo4(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCoverage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineCoverage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCoverage> findByPriority3(int priority) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineCoverage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCoverage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineCoverage> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineCoverage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineCoverage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCoverage> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCoverage> findByCoverageNo5(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByCargoClass(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineCoverage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineCoverage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCoverage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCoverage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineCoverage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCoverage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCoverage> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineCoverage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineCoverage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineCoverage> findByCoverageNo6(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<MarineCoverage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineCoverage> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineCoverage> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCoverage> findByCoverageNo7(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, MARINE_REF, UPDATED_TS, EFFECTIVE_DATE, SETTLEMENT_DATE FROM QNM.MARINE_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

}
