/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCancellationRepository - generated from the policy administration domain model; maintained by hand since 2011-02-16.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags liability cancellation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1999-11-06
 */
@Repository
public class LiabilityCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityCancellation> MAPPER = (rs, row) -> {
        LiabilityCancellation entity = new LiabilityCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public LiabilityCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityCancellation> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityCancellation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCancellation> findByRemarks(String remarks) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<LiabilityCancellation> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<LiabilityCancellation> findByRemarks2(String remarks) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCancellation> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityCancellation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCancellation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityCancellation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCancellation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCancellation> findByRemarks3(String remarks) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCancellation> findByQuantity(int quantity) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityCancellation> findByPerilCode(String perilCode) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<LiabilityCancellation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCancellation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCancellation> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityCancellation> findByQuantity2(int quantity) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityCancellation> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCancellation> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityCancellation> findByLiabilityRef7(String liabilityRef) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCancellation> findByRemarks4(String remarks) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilityCancellation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, LIABILITY_REF, DEDUCTIBLE_AMOUNT, SETTLEMENT_DATE, GROSS_AMOUNT FROM QNM.LIABILITY_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
