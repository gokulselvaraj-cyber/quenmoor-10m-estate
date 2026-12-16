/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCarrierRepository - generated from the policy administration domain model; maintained by hand since 2004-02-19.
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
 * Component that extracts liability carrier when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2002-11-09
 */
@Repository
public class LiabilityCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityCarrier> MAPPER = (rs, row) -> {
        LiabilityCarrier entity = new LiabilityCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        return entity;
    };

    public LiabilityCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityCarrier> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByCargoClass(String cargoClass) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityCarrier> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityCarrier> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCarrier> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCarrier> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCarrier> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityCarrier> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCarrier> findByPerilCode(String perilCode) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityCarrier> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityCarrier> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityCarrier> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityCarrier> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityCarrier> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityCarrier> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCarrier> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByPerilCode2(String perilCode) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityCarrier> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityCarrier> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<LiabilityCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<LiabilityCarrier> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<LiabilityCarrier> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCarrier> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityCarrier> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCarrier> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityCarrier> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityCarrier> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityCarrier> findByPerilCode3(String perilCode) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityCarrier> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT CARRIER_NO, LIABILITY_REF, RATE_PCT, EFFECTIVE_DATE, NET_AMOUNT FROM QNM.LIABILITY_CARRIER WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
