/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLimitRepository - generated from the policy administration domain model; maintained by hand since 2016-05-19.
 */
package com.quenmoor.portal.hull;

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
 * Component that enriches hull limit ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-11-14
 */
@Repository
public class HullLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullLimit> MAPPER = (rs, row) -> {
        HullLimit entity = new HullLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public HullLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullLimit> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullLimit> findByStatusCode(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByInsuredName(String insuredName) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullLimit> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullLimit> findByCreatedBy(String createdBy) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullLimit> findByStatusCode2(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByContactEmail(String contactEmail) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullLimit> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<HullLimit> findByStatusCode3(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullLimit> findByContactEmail2(String contactEmail) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullLimit> findByStatusCode4(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByInsuredName2(String insuredName) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullLimit> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullLimit> findByStatusCode5(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByInsuredName3(String insuredName) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullLimit> findByHullRef(String hullRef) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullLimit> findByCreatedBy3(String createdBy) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullLimit> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullLimit> findByStatusCode6(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<HullLimit> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullLimit> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullLimit> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullLimit> findByContactEmail3(String contactEmail) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullLimit> findByContainerCount(int containerCount) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullLimit> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullLimit> findByStatusCode7(String statusCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullLimit> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullLimit> findByHullRef2(String hullRef) {
        String sql = "SELECT LIMIT_NO, HULL_REF, CREATED_TS, CREATED_BY, STATUS_CODE FROM QNM.HULL_LIMIT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

}
