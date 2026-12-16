/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandClaimRepository - generated from the policy administration domain model; maintained by hand since 2018-12-22.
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
 * Component that flags inland claim when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2012-01-08
 */
@Repository
public class InlandClaimRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandClaim> MAPPER = (rs, row) -> {
        InlandClaim entity = new InlandClaim();
        entity.setClaimNo(rs.getString("CLAIM_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public InlandClaimRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandClaim> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findByInlandRef(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findByRemarks(String remarks) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandClaim> findByInlandRef2(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByClaimNo(String claimNo) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<InlandClaim> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandClaim> findByClaimNo2(String claimNo) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<InlandClaim> findByPerilCode(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByPerilCode2(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findByRemarks2(String remarks) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandClaim> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByPerilCode3(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findByInlandRef3(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findByInlandRef4(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findByRemarks3(String remarks) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandClaim> findByClaimNo3(String claimNo) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

    public List<InlandClaim> findByRemarks4(String remarks) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandClaim> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandClaim> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandClaim> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findByInlandRef5(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandClaim> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandClaim> findByPerilCode4(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandClaim> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandClaim> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findByInlandRef6(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandClaim> findByLineCount(int lineCount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandClaim> findByPerilCode5(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findByInlandRef7(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findByPerilCode6(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandClaim> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandClaim> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandClaim> findByLineCount2(int lineCount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandClaim> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandClaim> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandClaim> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandClaim> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<InlandClaim> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandClaim> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandClaim> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandClaim> findByInlandRef8(String inlandRef) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandClaim> findByPerilCode7(String perilCode) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandClaim> findByClaimNo4(String claimNo) {
        String sql = "SELECT CLAIM_NO, INLAND_REF, EFFECTIVE_DATE, CREATED_TS, GROSS_WEIGHT_KG FROM QNM.INLAND_CLAIM WHERE CLAIM_NO = ?";
        return jdbc.query(sql, MAPPER, claimNo);
    }

}
