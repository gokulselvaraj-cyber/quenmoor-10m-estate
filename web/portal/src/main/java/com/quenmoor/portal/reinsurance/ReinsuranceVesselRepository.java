/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVesselRepository - generated from the policy administration domain model; maintained by hand since 1997-08-11.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves reinsurance vessel when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2020-05-08
 */
@Repository
public class ReinsuranceVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceVessel> MAPPER = (rs, row) -> {
        ReinsuranceVessel entity = new ReinsuranceVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ReinsuranceVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceVessel> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceVessel> findByTreatyRef(String treatyRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceVessel> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceVessel> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceVessel> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceVessel> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVessel> findByCountryCode(String countryCode) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceVessel> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceVessel> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceVessel> findByCountryCode2(String countryCode) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceVessel> findByCountryCode3(String countryCode) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceVessel> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceVessel> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceVessel> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceVessel> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceVessel> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceVessel> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceVessel> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ReinsuranceVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ReinsuranceVessel> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceVessel> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceVessel> findByVesselNo3(String vesselNo) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ReinsuranceVessel> findByCountryCode4(String countryCode) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceVessel> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVessel> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceVessel> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVessel> findByCreatedBy(String createdBy) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceVessel> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceVessel> findByVesselNo4(String vesselNo) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ReinsuranceVessel> findByCreatedBy2(String createdBy) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceVessel> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceVessel> findByVesselNo5(String vesselNo) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ReinsuranceVessel> findByCountryCode5(String countryCode) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceVessel> findByCreatedBy3(String createdBy) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceVessel> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT VESSEL_NO, REINSURANCE_REF, UPDATED_TS, GROSS_AMOUNT, COUNTRY_CODE FROM QNM.REINSURANCE_VESSEL WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
