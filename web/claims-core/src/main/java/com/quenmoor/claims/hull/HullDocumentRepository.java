/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullDocumentRepository - generated from the policy administration domain model; maintained by hand since 2023-09-11.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on hull document for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2006-05-14
 */
@Repository
public class HullDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullDocument> MAPPER = (rs, row) -> {
        HullDocument entity = new HullDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullDocument> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullDocument> findByPriority(int priority) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullDocument> findByVesselName(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<HullDocument> findByHullRef(String hullRef) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullDocument> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullDocument> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<HullDocument> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullDocument> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDocument> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDocument> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullDocument> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullDocument> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullDocument> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullDocument> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<HullDocument> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<HullDocument> findByPriority2(int priority) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullDocument> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT DOCUMENT_NO, HULL_REF, RATE_PCT, SUM_INSURED, PRIORITY FROM QNM.HULL_DOCUMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
