/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceLimitRepository - generated from the policy administration domain model; maintained by hand since 2023-01-22.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags reinsurance limit ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2005-08-18
 */
@Repository
public class ReinsuranceLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceLimit> MAPPER = (rs, row) -> {
        ReinsuranceLimit entity = new ReinsuranceLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public ReinsuranceLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceLimit> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLimit> findByCreatedBy(String createdBy) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceLimit> findByPerilCode(String perilCode) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceLimit> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ReinsuranceLimit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceLimit> findByPerilCode2(String perilCode) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceLimit> findByPerilCode3(String perilCode) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceLimit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceLimit> findByPerilCode4(String perilCode) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceLimit> findByPerilCode5(String perilCode) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceLimit> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, REINSURANCE_REF, VOYAGE_REF, PORT_OF_DISCHARGE, CREATED_BY FROM QNM.REINSURANCE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

}
