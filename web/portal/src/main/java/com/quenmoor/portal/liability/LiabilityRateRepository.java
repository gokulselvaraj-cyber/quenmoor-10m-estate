/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRateRepository - generated from the policy administration domain model; maintained by hand since 2014-02-18.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on liability rate before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2013-03-16
 */
@Repository
public class LiabilityRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityRate> MAPPER = (rs, row) -> {
        LiabilityRate entity = new LiabilityRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public LiabilityRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityRate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByVesselName(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByVesselName2(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRate> findByContactEmail(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByContainerCount(int containerCount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRate> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByVesselName3(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByVesselName4(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<LiabilityRate> findByVesselName5(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByVesselName6(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRate> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<LiabilityRate> findByContainerCount2(int containerCount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRate> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByContainerCount3(int containerCount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRate> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByContactEmail5(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRate> findByContactEmail6(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRate> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByVesselName7(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByVesselName8(String vesselName) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityRate> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityRate> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByRateNo3(String rateNo) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<LiabilityRate> findByContainerCount4(int containerCount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityRate> findByRateNo4(String rateNo) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<LiabilityRate> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityRate> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityRate> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityRate> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityRate> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityRate> findByRateNo5(String rateNo) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<LiabilityRate> findByContactEmail7(String contactEmail) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityRate> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityRate> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT RATE_NO, LIABILITY_REF, VESSEL_NAME, PORT_OF_LOADING, CURRENCY_CODE FROM QNM.LIABILITY_RATE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

}
