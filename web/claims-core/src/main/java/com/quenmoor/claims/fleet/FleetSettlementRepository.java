/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSettlementRepository - generated from the policy administration domain model; maintained by hand since 2004-08-18.
 */
package com.quenmoor.claims.fleet;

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
 * Component that enriches fleet settlement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2013-04-17
 */
@Repository
public class FleetSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetSettlement> MAPPER = (rs, row) -> {
        FleetSettlement entity = new FleetSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public FleetSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetSettlement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSettlement> findByCountryCode(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetSettlement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSettlement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetSettlement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetSettlement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetSettlement> findByCountryCode2(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetSettlement> findByFleetRef(String fleetRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSettlement> findByPerilCode(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByPerilCode2(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetSettlement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetSettlement> findByPerilCode3(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetSettlement> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<FleetSettlement> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSettlement> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByPerilCode4(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<FleetSettlement> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetSettlement> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetSettlement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByFleetRef2(String fleetRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSettlement> findByFleetRef3(String fleetRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSettlement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByCountryCode3(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetSettlement> findByPerilCode5(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetSettlement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSettlement> findByCountryCode4(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetSettlement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByCountryCode5(String countryCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetSettlement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetSettlement> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetSettlement> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<FleetSettlement> findByFleetRef4(String fleetRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetSettlement> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetSettlement> findByPerilCode6(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetSettlement> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSettlement> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetSettlement> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetSettlement> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<FleetSettlement> findBySettlementNo3(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<FleetSettlement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetSettlement> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetSettlement> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetSettlement> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetSettlement> findByPerilCode7(String perilCode) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetSettlement> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT SETTLEMENT_NO, FLEET_REF, SUM_INSURED, VOYAGE_REF, PORT_OF_LOADING FROM QNM.FLEET_SETTLEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
