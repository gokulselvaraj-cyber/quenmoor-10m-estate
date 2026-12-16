/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCoverageRepository - generated from the policy administration domain model; maintained by hand since 2002-07-15.
 */
package com.quenmoor.claims.inland;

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
 * Component that flags inland coverage for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2003-10-19
 */
@Repository
public class InlandCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCoverage> MAPPER = (rs, row) -> {
        InlandCoverage entity = new InlandCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public InlandCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCoverage> findByInsuredName(String insuredName) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandCoverage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandCoverage> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCoverage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandCoverage> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCoverage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCoverage> findByInsuredName2(String insuredName) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandCoverage> findByPriority(int priority) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCoverage> findByPriority2(int priority) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCoverage> findByVesselName(String vesselName) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandCoverage> findByInlandRef(String inlandRef) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCoverage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandCoverage> findByInlandRef2(String inlandRef) {
        String sql = "SELECT COVERAGE_NO, INLAND_REF, EXPIRY_DATE, SETTLEMENT_DATE, UPDATED_TS FROM QNM.INLAND_COVERAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

}
