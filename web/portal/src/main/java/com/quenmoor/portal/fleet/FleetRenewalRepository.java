/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRenewalRepository - generated from the policy administration domain model; maintained by hand since 2004-10-12.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates fleet renewal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2013-03-23
 */
@Repository
public class FleetRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetRenewal> MAPPER = (rs, row) -> {
        FleetRenewal entity = new FleetRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public FleetRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetRenewal> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRenewal> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetRenewal> findByContainerCount(int containerCount) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<FleetRenewal> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetRenewal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetRenewal> findByInsuredName(String insuredName) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRenewal> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetRenewal> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRenewal> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetRenewal> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRenewal> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRenewal> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetRenewal> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<FleetRenewal> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetRenewal> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetRenewal> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetRenewal> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRenewal> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetRenewal> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRenewal> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetRenewal> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetRenewal> findByInsuredName2(String insuredName) {
        String sql = "SELECT RENEWAL_NO, FLEET_REF, CURRENCY_CODE, CONTAINER_COUNT, EFFECTIVE_DATE FROM QNM.FLEET_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
