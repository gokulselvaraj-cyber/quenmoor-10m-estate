/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullClaimRepository - generated from the policy administration domain model; maintained by hand since 2021-11-06.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives hull claim for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2015-02-11
 */
@Repository
public class HullClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullClaim> MAPPER = (rs, row) -> {
        HullClaim entity = new HullClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public HullClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullClaim> findByHullRef(String hullRef) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullClaim> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<HullClaim> findByPriority(int priority) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<HullClaim> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullClaim> findByHullRef2(String hullRef) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullClaim> findByLineCount(int lineCount) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullClaim> findByPriority2(int priority) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullClaim> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullClaim> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullClaim> findByHullRef3(String hullRef) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, HULL_REF, PERIL_CODE, CONTACT_EMAIL, PRIORITY FROM QNM.HULL_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

}
