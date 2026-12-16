/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityVoyageRepository - generated from the policy administration domain model; maintained by hand since 1998-08-10.
 */
package com.quenmoor.claims.liability;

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
 * Component that posts liability voyage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2011-08-14
 */
@Repository
public class LiabilityVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityVoyage> MAPPER = (rs, row) -> {
        LiabilityVoyage entity = new LiabilityVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public LiabilityVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityVoyage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityVoyage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityVoyage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityVoyage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityVoyage> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityVoyage> findByCreatedBy(String createdBy) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVoyage> findByCreatedBy2(String createdBy) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityVoyage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityVoyage> findByContainerCount(int containerCount) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<LiabilityVoyage> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityVoyage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityVoyage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityVoyage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<LiabilityVoyage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityVoyage> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, LIABILITY_REF, CREATED_BY, CONTAINER_COUNT, LINE_COUNT FROM QNM.LIABILITY_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
