/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRouteRepository - generated from the policy administration domain model; maintained by hand since 2012-08-16.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves reinsurance route ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2023-02-22
 */
@Repository
public class ReinsuranceRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceRoute> MAPPER = (rs, row) -> {
        ReinsuranceRoute entity = new ReinsuranceRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public ReinsuranceRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceRoute> findByQuantity(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRoute> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByCreatedBy(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByQuantity2(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRoute> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceRoute> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByCreatedBy4(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ReinsuranceRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRoute> findByVesselName(String vesselName) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRoute> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceRoute> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByCreatedBy5(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByQuantity3(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceRoute> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ReinsuranceRoute> findByRemarks2(String remarks) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRoute> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceRoute> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ReinsuranceRoute> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByCreatedBy6(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByVesselName2(String vesselName) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRoute> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByRemarks3(String remarks) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceRoute> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceRoute> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<ReinsuranceRoute> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceRoute> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceRoute> findByVesselName3(String vesselName) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRoute> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceRoute> findByCreatedBy7(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceRoute> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByRatePct10(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByRatePct11(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByCreatedBy8(String createdBy) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceRoute> findByVesselName4(String vesselName) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRoute> findByRatePct12(BigDecimal ratePct) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceRoute> findByQuantity4(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRoute> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceRoute> findByVesselName5(String vesselName) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceRoute> findByQuantity5(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceRoute> findByQuantity6(int quantity) {
        String sql = "SELECT ROUTE_NO, REINSURANCE_REF, CREATED_BY, TAX_AMOUNT, DEDUCTIBLE_AMOUNT FROM QNM.REINSURANCE_ROUTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
