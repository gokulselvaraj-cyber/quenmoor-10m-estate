/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCurrencyRepository - generated from the policy administration domain model; maintained by hand since 1995-07-04.
 */
package com.quenmoor.claims.marine;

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
 * Component that screens marine currency so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2014-07-02
 */
@Repository
public class MarineCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCurrency> MAPPER = (rs, row) -> {
        MarineCurrency entity = new MarineCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public MarineCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCurrency> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCurrency> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCurrency> findByStatusCode(String statusCode) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<MarineCurrency> findByVesselName(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByVesselName2(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByLineCount(int lineCount) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCurrency> findByVesselName3(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByStatusCode2(String statusCode) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCurrency> findByVesselName4(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineCurrency> findByLineCount2(int lineCount) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCurrency> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineCurrency> findByQuantity(int quantity) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCurrency> findByLineCount3(int lineCount) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCurrency> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCurrency> findByLineCount4(int lineCount) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCurrency> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineCurrency> findByStatusCode3(String statusCode) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCurrency> findByMarineRef(String marineRef) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCurrency> findByVesselName5(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByQuantity2(int quantity) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCurrency> findByVesselName6(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByQuantity3(int quantity) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCurrency> findByMarineRef2(String marineRef) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCurrency> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineCurrency> findByStatusCode4(String statusCode) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineCurrency> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineCurrency> findByInsuredName(String insuredName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCurrency> findByInsuredName2(String insuredName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCurrency> findByQuantity4(int quantity) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<MarineCurrency> findByVesselName7(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByQuantity5(int quantity) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineCurrency> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCurrency> findByMarineRef3(String marineRef) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCurrency> findByVesselName8(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineCurrency> findByInsuredName3(String insuredName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<MarineCurrency> findByVesselName9(String vesselName) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, MARINE_REF, LIEN_FLAG, RATE_PCT, BROKER_REF FROM QNM.MARINE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

}
