/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPremiumRepository - generated from the policy administration domain model; maintained by hand since 2018-12-01.
 */
package com.quenmoor.portal.fleet;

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
 * Component that re-rates fleet premium for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1997-10-16
 */
@Repository
public class FleetPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetPremium> MAPPER = (rs, row) -> {
        FleetPremium entity = new FleetPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public FleetPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<FleetPremium> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetPremium> findByVesselName(String vesselName) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetPremium> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetPremium> findByFleetRef(String fleetRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPremium> findByRemarks(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findByRemarks2(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetPremium> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetPremium> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetPremium> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetPremium> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPremium> findByPerilCode(String perilCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPremium> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPremium> findByCargoClass(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPremium> findByFleetRef2(String fleetRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPremium> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetPremium> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPremium> findByPerilCode2(String perilCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPremium> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPremium> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<FleetPremium> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findByVesselName2(String vesselName) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetPremium> findByRemarks3(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPremium> findByRemarks4(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPremium> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<FleetPremium> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetPremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetPremium> findByVesselName3(String vesselName) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetPremium> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPremium> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetPremium> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetPremium> findByRemarks5(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetPremium> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPremium> findByPremiumNo4(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<FleetPremium> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetPremium> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPremium> findByRemarks6(String remarks) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPremium> findByPremiumNo5(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<FleetPremium> findByPerilCode3(String perilCode) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetPremium> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PREMIUM_NO, FLEET_REF, UPDATED_TS, REMARKS, TREATY_REF FROM QNM.FLEET_PREMIUM WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
