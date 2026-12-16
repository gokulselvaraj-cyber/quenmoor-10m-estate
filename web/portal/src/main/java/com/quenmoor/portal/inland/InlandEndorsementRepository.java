/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2004-04-19.
 */
package com.quenmoor.portal.inland;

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
 * Component that approves inland endorsement for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2016-04-19
 */
@Repository
public class InlandEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandEndorsement> MAPPER = (rs, row) -> {
        InlandEndorsement entity = new InlandEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public InlandEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandEndorsement> findByContainerCount(int containerCount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandEndorsement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByEndorsementNo2(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByContainerCount2(int containerCount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandEndorsement> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByEndorsementNo3(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByPriority(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandEndorsement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandEndorsement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByPriority2(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandEndorsement> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandEndorsement> findByVesselName(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandEndorsement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandEndorsement> findByPriority3(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandEndorsement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandEndorsement> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandEndorsement> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByEndorsementNo4(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandEndorsement> findByInlandRef(String inlandRef) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandEndorsement> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByVesselName2(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandEndorsement> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandEndorsement> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByEndorsementNo5(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandEndorsement> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByEndorsementNo6(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<InlandEndorsement> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandEndorsement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandEndorsement> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandEndorsement> findByInlandRef2(String inlandRef) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandEndorsement> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByPriority4(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandEndorsement> findByVesselName3(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandEndorsement> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByInlandRef3(String inlandRef) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandEndorsement> findByContainerCount3(int containerCount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandEndorsement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandEndorsement> findByVesselName4(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandEndorsement> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandEndorsement> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandEndorsement> findByPriority5(int priority) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandEndorsement> findByExpiryDate9(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandEndorsement> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandEndorsement> findByVesselName5(String vesselName) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandEndorsement> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandEndorsement> findByExpiryDate10(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandEndorsement> findByExpiryDate11(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, INLAND_REF, CREATED_TS, NET_AMOUNT, LIEN_FLAG FROM QNM.INLAND_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
