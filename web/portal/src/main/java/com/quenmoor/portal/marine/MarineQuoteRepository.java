/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineQuoteRepository - generated from the policy administration domain model; maintained by hand since 2000-11-02.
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
 * Component that reverses marine quote for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2004-09-19
 */
@Repository
public class MarineQuoteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineQuote> MAPPER = (rs, row) -> {
        MarineQuote entity = new MarineQuote();
        entity.setQuoteNo(rs.getString("QUOTE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public MarineQuoteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineQuote> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineQuote> findByQuantity(int quantity) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineQuote> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineQuote> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineQuote> findByMarineRef(String marineRef) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineQuote> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineQuote> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineQuote> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineQuote> findByCargoClass(String cargoClass) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineQuote> findByCountryCode(String countryCode) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineQuote> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineQuote> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineQuote> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineQuote> findByStatusCode(String statusCode) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineQuote> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineQuote> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineQuote> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineQuote> findByQuoteNo(String quoteNo) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<MarineQuote> findByCountryCode2(String countryCode) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineQuote> findByStatusCode2(String statusCode) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineQuote> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineQuote> findByMarineRef2(String marineRef) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineQuote> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineQuote> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineQuote> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineQuote> findByQuantity2(int quantity) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineQuote> findByMarineRef3(String marineRef) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineQuote> findByQuoteNo2(String quoteNo) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<MarineQuote> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineQuote> findByMarineRef4(String marineRef) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineQuote> findByQuoteNo3(String quoteNo) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUOTE_NO = ?";
        return jdbc.query(sql, MAPPER, quoteNo);
    }

    public List<MarineQuote> findByQuantity3(int quantity) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineQuote> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineQuote> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineQuote> findByCargoClass2(String cargoClass) {
        String sql = "SELECT QUOTE_NO, MARINE_REF, QUANTITY, RESERVE_AMOUNT, COUNTRY_CODE FROM QNM.MARINE_QUOTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
