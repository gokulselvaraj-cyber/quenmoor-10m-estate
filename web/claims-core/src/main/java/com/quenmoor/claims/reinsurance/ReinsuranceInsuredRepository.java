/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInsuredRepository - generated from the policy administration domain model; maintained by hand since 2024-07-15.
 */
package com.quenmoor.claims.reinsurance;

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
 * Component that enriches reinsurance insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2001-01-21
 */
@Repository
public class ReinsuranceInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceInsured> MAPPER = (rs, row) -> {
        ReinsuranceInsured entity = new ReinsuranceInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public ReinsuranceInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceInsured> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceInsured> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInsured> findByRemarks(String remarks) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceInsured> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInsured> findByVesselName(String vesselName) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceInsured> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceInsured> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInsured> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ReinsuranceInsured> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInsured> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInsured> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInsured> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceInsured> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInsured> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceInsured> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceInsured> findByVesselName2(String vesselName) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceInsured> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceInsured> findByRemarks2(String remarks) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceInsured> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInsured> findByRemarks3(String remarks) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceInsured> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceInsured> findByVesselName3(String vesselName) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceInsured> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInsured> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInsured> findByRemarks4(String remarks) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceInsured> findByVesselName4(String vesselName) {
        String sql = "SELECT INSURED_NO, REINSURANCE_REF, NET_AMOUNT, SURVEYOR_REF, SETTLEMENT_DATE FROM QNM.REINSURANCE_INSURED WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
