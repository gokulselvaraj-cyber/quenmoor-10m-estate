/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2003-03-23.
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
 * Component that archives liability reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2009-07-10
 */
@Repository
public class LiabilityReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityReconciliation> MAPPER = (rs, row) -> {
        LiabilityReconciliation entity = new LiabilityReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public LiabilityReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityReconciliation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityReconciliation> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByInsuredName(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByCreatedBy(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByInsuredName2(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityReconciliation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByInsuredName3(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityReconciliation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityReconciliation> findByReconciliationNo4(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findByPriority(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findByInsuredName4(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityReconciliation> findByInsuredName5(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityReconciliation> findByPriority2(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByPriority3(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByCreatedBy5(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findByReconciliationNo5(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityReconciliation> findByPriority4(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByPriority5(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityReconciliation> findByInsuredName6(String insuredName) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityReconciliation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityReconciliation> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityReconciliation> findByCreatedBy6(String createdBy) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityReconciliation> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByPriority6(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityReconciliation> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityReconciliation> findByReconciliationNo6(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<LiabilityReconciliation> findByPriority7(int priority) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityReconciliation> findByReconciliationNo7(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, LIABILITY_REF, VOYAGE_REF, DEDUCTIBLE_AMOUNT, CANCELLED_FLAG FROM QNM.LIABILITY_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

}
