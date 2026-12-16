/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerStatementRepository - generated from the policy administration domain model; maintained by hand since 2001-11-28.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on broker statement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2011-02-11
 */
@Repository
public class BrokerStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerStatement> MAPPER = (rs, row) -> {
        BrokerStatement entity = new BrokerStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public BrokerStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerStatement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByTreatyRef(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerStatement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerStatement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<BrokerStatement> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerStatement> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerStatement> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerStatement> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerStatement> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerStatement> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<BrokerStatement> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerStatement> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerStatement> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerStatement> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<BrokerStatement> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerStatement> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerStatement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerStatement> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, BROKER_REF, EFFECTIVE_DATE, RATE_PCT, TREATY_REF FROM QNM.BROKER_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

}
