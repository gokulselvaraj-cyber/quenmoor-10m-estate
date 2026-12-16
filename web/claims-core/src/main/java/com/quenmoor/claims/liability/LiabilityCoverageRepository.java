/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCoverageRepository - generated from the policy administration domain model; maintained by hand since 2021-03-08.
 */
package com.quenmoor.claims.liability;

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
 * Component that recalculates liability coverage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2015-09-11
 */
@Repository
public class LiabilityCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityCoverage> MAPPER = (rs, row) -> {
        LiabilityCoverage entity = new LiabilityCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public LiabilityCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityCoverage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByRemarks(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByStatusCode(String statusCode) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCoverage> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCoverage> findByBrokerRef(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCoverage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityCoverage> findByStatusCode2(String statusCode) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCoverage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityCoverage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCoverage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<LiabilityCoverage> findByRemarks2(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCoverage> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCoverage> findByStatusCode3(String statusCode) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCoverage> findByRemarks3(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCoverage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCoverage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCoverage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByStatusCode4(String statusCode) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCoverage> findByRemarks4(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityCoverage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByCoverageNo2(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<LiabilityCoverage> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityCoverage> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCoverage> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByRemarks5(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityCoverage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityCoverage> findByRemarks6(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityCoverage> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityCoverage> findByCoverageNo3(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<LiabilityCoverage> findByCoverageNo4(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<LiabilityCoverage> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCoverage> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCoverage> findByRemarks7(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityCoverage> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCoverage> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCoverage> findByStatusCode5(String statusCode) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCoverage> findByRemarks8(String remarks) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCoverage> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT COVERAGE_NO, LIABILITY_REF, EFFECTIVE_DATE, REMARKS, STATUS_CODE FROM QNM.LIABILITY_COVERAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
