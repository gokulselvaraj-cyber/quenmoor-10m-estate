/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2020-12-16.
 */
package com.quenmoor.claims.offshore;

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
 * Component that allocates offshore currency so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-09-19
 */
@Repository
public class OffshoreCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCurrency> MAPPER = (rs, row) -> {
        OffshoreCurrency entity = new OffshoreCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public OffshoreCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCurrency> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCurrency> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCurrency> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreCurrency> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCurrency> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCurrency> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreCurrency> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreCurrency> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCurrency> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByQuantity(int quantity) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreCurrency> findByLineCount(int lineCount) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreCurrency> findByCountryCode(String countryCode) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCurrency> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreCurrency> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreCurrency> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreCurrency> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByCountryCode2(String countryCode) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCurrency> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreCurrency> findByCountryCode3(String countryCode) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCurrency> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByCountryCode4(String countryCode) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCurrency> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreCurrency> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreCurrency> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<OffshoreCurrency> findByLineCount2(int lineCount) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<OffshoreCurrency> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCurrency> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreCurrency> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCurrency> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<OffshoreCurrency> findByCountryCode5(String countryCode) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreCurrency> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCurrency> findByLineCount3(int lineCount) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<OffshoreCurrency> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCurrency> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT CURRENCY_NO, OFFSHORE_REF, COUNTRY_CODE, LINE_COUNT, BROKER_REF FROM QNM.OFFSHORE_CURRENCY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
