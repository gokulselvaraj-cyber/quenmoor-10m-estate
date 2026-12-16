/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRateRepository - generated from the policy administration domain model; maintained by hand since 2018-05-10.
 */
package com.quenmoor.portal.broker;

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
 * Component that reconciles broker rate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-05-13
 */
@Repository
public class BrokerRateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerRate> MAPPER = (rs, row) -> {
        BrokerRate entity = new BrokerRate();
        entity.setRateNo(rs.getString("RATE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public BrokerRateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerRate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerRate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRate> findByCreatedBy(String createdBy) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerRate> findByCountryCode(String countryCode) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRate> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerRate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRate> findByCountryCode2(String countryCode) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRate> findByCountryCode3(String countryCode) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRate> findByLineCount(int lineCount) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerRate> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerRate> findByRateNo(String rateNo) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<BrokerRate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findByCargoClass(String cargoClass) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerRate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerRate> findByCountryCode4(String countryCode) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerRate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRate> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerRate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRate> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerRate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRate> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRate> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerRate> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerRate> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerRate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerRate> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerRate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerRate> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerRate> findByRateNo2(String rateNo) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE RATE_NO = ?";
        return jdbc.query(sql, MAPPER, rateNo);
    }

    public List<BrokerRate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerRate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerRate> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT RATE_NO, BROKER_REF, SURVEYOR_REF, CANCELLED_FLAG, UPDATED_TS FROM QNM.BROKER_RATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
