/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineBinderRepository - generated from the policy administration domain model; maintained by hand since 2002-07-27.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates marine binder for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-10-27
 */
@Repository
public class MarineBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineBinder> MAPPER = (rs, row) -> {
        MarineBinder entity = new MarineBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public MarineBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineBinder> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineBinder> findByBrokerRef(String brokerRef) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineBinder> findByMarineRef(String marineRef) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineBinder> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineBinder> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineBinder> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineBinder> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineBinder> findByInsuredName(String insuredName) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineBinder> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineBinder> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineBinder> findByMarineRef2(String marineRef) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineBinder> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineBinder> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineBinder> findByCountryCode(String countryCode) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineBinder> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineBinder> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineBinder> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineBinder> findByVesselName(String vesselName) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineBinder> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineBinder> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineBinder> findByRemarks(String remarks) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineBinder> findByCargoClass(String cargoClass) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineBinder> findByVesselName2(String vesselName) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineBinder> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<MarineBinder> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineBinder> findByRemarks2(String remarks) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineBinder> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineBinder> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT BINDER_NO, MARINE_REF, COUNTRY_CODE, RATE_PCT, BROKER_REF FROM QNM.MARINE_BINDER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
