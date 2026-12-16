/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerBordereauRepository - generated from the policy administration domain model; maintained by hand since 2001-06-11.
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
 * Component that reports on broker bordereau when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1996-11-10
 */
@Repository
public class BrokerBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerBordereau> MAPPER = (rs, row) -> {
        BrokerBordereau entity = new BrokerBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public BrokerBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerBordereau> findByInsuredName(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerBordereau> findByInsuredName2(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerBordereau> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByInsuredName3(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerBordereau> findByTreatyRef(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerBordereau> findByPriority(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByPriority2(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByPriority3(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<BrokerBordereau> findByPriority4(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByInsuredName4(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerBordereau> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByBrokerRef(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerBordereau> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByInsuredName5(String insuredName) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerBordereau> findByBordereauNo2(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<BrokerBordereau> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerBordereau> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerBordereau> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerBordereau> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerBordereau> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerBordereau> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerBordereau> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerBordereau> findByBordereauNo3(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<BrokerBordereau> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerBordereau> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerBordereau> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerBordereau> findByPriority5(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByPriority6(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerBordereau> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerBordereau> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByPriority7(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByBordereauNo4(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<BrokerBordereau> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerBordereau> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByPortOfDischarge9(String portOfDischarge) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerBordereau> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerBordereau> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerBordereau> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerBordereau> findByPriority8(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerBordereau> findByPriority9(int priority) {
        String sql = "SELECT BORDEREAU_NO, BROKER_REF, RESERVE_AMOUNT, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_BORDEREAU WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
