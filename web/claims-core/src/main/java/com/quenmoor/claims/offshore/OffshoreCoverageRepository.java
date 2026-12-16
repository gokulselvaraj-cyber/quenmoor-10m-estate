/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCoverageRepository - generated from the policy administration domain model; maintained by hand since 2003-11-24.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags offshore coverage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-01-10
 */
@Repository
public class OffshoreCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCoverage> MAPPER = (rs, row) -> {
        OffshoreCoverage entity = new OffshoreCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public OffshoreCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCoverage> findByStatusCode(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findByCountryCode(String countryCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCoverage> findByCountryCode2(String countryCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCoverage> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreCoverage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCoverage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreCoverage> findByContainerCount(int containerCount) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreCoverage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCoverage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreCoverage> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreCoverage> findByCountryCode3(String countryCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCoverage> findByStatusCode2(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findByStatusCode3(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreCoverage> findByCountryCode4(String countryCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCoverage> findByStatusCode4(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCoverage> findByStatusCode5(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findByStatusCode6(String statusCode) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCoverage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, OFFSHORE_REF, UPDATED_TS, CONTAINER_COUNT, LIEN_FLAG FROM QNM.OFFSHORE_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
