/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCarrierRepository - generated from the policy administration domain model; maintained by hand since 2005-08-23.
 */
package com.quenmoor.portal.marine;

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
 * Component that loads marine carrier when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2014-03-26
 */
@Repository
public class MarineCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCarrier> MAPPER = (rs, row) -> {
        MarineCarrier entity = new MarineCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public MarineCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<MarineCarrier> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCarrier> findByMarineRef(String marineRef) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCarrier> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineCarrier> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCarrier> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCarrier> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineCarrier> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineCarrier> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineCarrier> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineCarrier> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineCarrier> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineCarrier> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<MarineCarrier> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCarrier> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCarrier> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<MarineCarrier> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCarrier> findByPriority(int priority) {
        String sql = "SELECT CARRIER_NO, MARINE_REF, CURRENCY_CODE, PRIORITY, LINE_COUNT FROM QNM.MARINE_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
