/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCancellationRepository - generated from the policy administration domain model; maintained by hand since 1996-05-11.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates transit cancellation ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2018-11-26
 */
@Repository
public class TransitCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCancellation> MAPPER = (rs, row) -> {
        TransitCancellation entity = new TransitCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public TransitCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<TransitCancellation> findByInsuredName(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByRemarks(String remarks) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitCancellation> findByInsuredName2(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitCancellation> findByInsuredName3(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByTransitRef(String transitRef) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCancellation> findByContainerCount(int containerCount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitCancellation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByCreatedBy(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByContainerCount2(int containerCount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitCancellation> findByInsuredName4(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitCancellation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCancellation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCancellation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCancellation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCancellation> findByTransitRef2(String transitRef) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCancellation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCancellation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCancellation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitCancellation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<TransitCancellation> findByInsuredName5(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<TransitCancellation> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCancellation> findByRemarks2(String remarks) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitCancellation> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitCancellation> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitCancellation> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitCancellation> findByRemarks3(String remarks) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<TransitCancellation> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitCancellation> findByInsuredName6(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<TransitCancellation> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitCancellation> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitCancellation> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitCancellation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitCancellation> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, TRANSIT_REF, INSURED_NAME, RESERVE_AMOUNT, SETTLEMENT_DATE FROM QNM.TRANSIT_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
