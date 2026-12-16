/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAllocationRepository - generated from the policy administration domain model; maintained by hand since 2000-05-11.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens reinsurance allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-04-06
 */
@Repository
public class ReinsuranceAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceAllocation> MAPPER = (rs, row) -> {
        ReinsuranceAllocation entity = new ReinsuranceAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public ReinsuranceAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceAllocation> findByPerilCode(String perilCode) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findByPerilCode2(String perilCode) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceAllocation> findByRemarks(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<ReinsuranceAllocation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceAllocation> findByLineCount(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAllocation> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAllocation> findByLineCount2(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAllocation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceAllocation> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAllocation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceAllocation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<ReinsuranceAllocation> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceAllocation> findByAllocationNo3(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<ReinsuranceAllocation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsuranceAllocation> findByRemarks2(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceAllocation> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findByRemarks3(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findByLineCount3(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findByRemarks4(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceAllocation> findByRemarks5(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findByRemarks6(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceAllocation> findByLineCount4(int lineCount) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceAllocation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceAllocation> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceAllocation> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAllocation> findByRemarks7(String remarks) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAllocation> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceAllocation> findByAllocationNo4(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, REINSURANCE_REF, BROKER_REF, LINE_COUNT, PERIL_CODE FROM QNM.REINSURANCE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

}
