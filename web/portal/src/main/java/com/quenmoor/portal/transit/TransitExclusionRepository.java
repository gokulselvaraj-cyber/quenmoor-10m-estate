/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitExclusionRepository - generated from the policy administration domain model; maintained by hand since 2016-02-25.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates transit exclusion for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2020-08-28
 */
@Repository
public class TransitExclusionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitExclusion> MAPPER = (rs, row) -> {
        TransitExclusion entity = new TransitExclusion();
        entity.setExclusionNo(rs.getString("EXCLUSION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public TransitExclusionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitExclusion> findByPerilCode(String perilCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitExclusion> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitExclusion> findByQuantity(int quantity) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExclusion> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitExclusion> findByStatusCode(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitExclusion> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitExclusion> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitExclusion> findByExclusionNo(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<TransitExclusion> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitExclusion> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitExclusion> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitExclusion> findByPriority(int priority) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitExclusion> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitExclusion> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitExclusion> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitExclusion> findByContactEmail2(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitExclusion> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitExclusion> findByCreatedBy3(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitExclusion> findByPerilCode3(String perilCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitExclusion> findByExclusionNo2(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<TransitExclusion> findByQuantity2(int quantity) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExclusion> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitExclusion> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitExclusion> findByCreatedBy4(String createdBy) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitExclusion> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitExclusion> findByPriority2(int priority) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitExclusion> findByContactEmail3(String contactEmail) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitExclusion> findByPerilCode4(String perilCode) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitExclusion> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitExclusion> findByExclusionNo3(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<TransitExclusion> findByExclusionNo4(String exclusionNo) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE EXCLUSION_NO = ?";
        return jdbc.query(sql, MAPPER, exclusionNo);
    }

    public List<TransitExclusion> findByPriority3(int priority) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitExclusion> findByQuantity3(int quantity) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExclusion> findByQuantity4(int quantity) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitExclusion> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitExclusion> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitExclusion> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitExclusion> findByPriority4(int priority) {
        String sql = "SELECT EXCLUSION_NO, TRANSIT_REF, STATUS_CODE, QUANTITY, DEDUCTIBLE_AMOUNT FROM QNM.TRANSIT_EXCLUSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
