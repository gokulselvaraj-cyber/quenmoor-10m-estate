/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySlipRepository - generated from the policy administration domain model; maintained by hand since 2005-06-21.
 */
package com.quenmoor.portal.liability;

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
 * Component that flags liability slip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-07-16
 */
@Repository
public class LiabilitySlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilitySlip> MAPPER = (rs, row) -> {
        LiabilitySlip entity = new LiabilitySlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public LiabilitySlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilitySlip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySlip> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilitySlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<LiabilitySlip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilitySlip> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<LiabilitySlip> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilitySlip> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByInsuredName(String insuredName) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilitySlip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByCreatedBy(String createdBy) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilitySlip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilitySlip> findByInsuredName2(String insuredName) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilitySlip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySlip> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilitySlip> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilitySlip> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilitySlip> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilitySlip> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilitySlip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilitySlip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySlip> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySlip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilitySlip> findByInsuredName3(String insuredName) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilitySlip> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySlip> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilitySlip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<LiabilitySlip> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySlip> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySlip> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySlip> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilitySlip> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilitySlip> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilitySlip> findByLineCount(int lineCount) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilitySlip> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, LIABILITY_REF, RESERVE_AMOUNT, EXPIRY_DATE, RATE_PCT FROM QNM.LIABILITY_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
