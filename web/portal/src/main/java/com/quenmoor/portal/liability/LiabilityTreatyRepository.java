/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityTreatyRepository - generated from the policy administration domain model; maintained by hand since 2012-04-24.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates liability treaty ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2004-01-18
 */
@Repository
public class LiabilityTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityTreaty> MAPPER = (rs, row) -> {
        LiabilityTreaty entity = new LiabilityTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public LiabilityTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityTreaty> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityTreaty> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityTreaty> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityTreaty> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityTreaty> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityTreaty> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityTreaty> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilityTreaty> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityTreaty> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityTreaty> findByContactEmail(String contactEmail) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityTreaty> findByCreatedBy(String createdBy) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityTreaty> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityTreaty> findByCreatedBy2(String createdBy) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityTreaty> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityTreaty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityTreaty> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<LiabilityTreaty> findByQuantity(int quantity) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityTreaty> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityTreaty> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityTreaty> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityTreaty> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityTreaty> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityTreaty> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityTreaty> findByContactEmail2(String contactEmail) {
        String sql = "SELECT TREATY_NO, LIABILITY_REF, SURVEYOR_REF, QUANTITY, CREATED_BY FROM QNM.LIABILITY_TREATY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
