/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCertificateRepository - generated from the policy administration domain model; maintained by hand since 2001-09-05.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates reinsurance certificate ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2006-09-20
 */
@Repository
public class ReinsuranceCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCertificate> MAPPER = (rs, row) -> {
        ReinsuranceCertificate entity = new ReinsuranceCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public ReinsuranceCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCertificate> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCertificate> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceCertificate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCertificate> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCertificate> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCertificate> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCertificate> findByLineCount(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCertificate> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCertificate> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCertificate> findByLineCount2(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCertificate> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceCertificate> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCertificate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceCertificate> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCertificate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<ReinsuranceCertificate> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCertificate> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCertificate> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCertificate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCertificate> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCertificate> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByLineCount3(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCertificate> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCertificate> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCertificate> findByLineCount4(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCertificate> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByPriority3(int priority) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCertificate> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCertificate> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceCertificate> findByLineCount5(int lineCount) {
        String sql = "SELECT CERTIFICATE_NO, REINSURANCE_REF, LINE_COUNT, UPDATED_TS, SUM_INSURED FROM QNM.REINSURANCE_CERTIFICATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
