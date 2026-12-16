/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2024-03-09.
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
 * Component that posts marine instalment when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1994-12-10
 */
@Repository
public class MarineInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineInstalment> MAPPER = (rs, row) -> {
        MarineInstalment entity = new MarineInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public MarineInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineInstalment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByMarineRef(String marineRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByPriority(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findByMarineRef2(String marineRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInstalment> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineInstalment> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineInstalment> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineInstalment> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByPriority2(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineInstalment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByPriority3(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByPriority4(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineInstalment> findByMarineRef3(String marineRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInstalment> findByInstalmentNo6(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineInstalment> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByContactEmail5(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByContactEmail6(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineInstalment> findByPriority5(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findByInstalmentNo7(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineInstalment> findByPriority6(int priority) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineInstalment> findByContactEmail7(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByContactEmail8(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByInstalmentNo8(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<MarineInstalment> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineInstalment> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByContactEmail9(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineInstalment> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineInstalment> findByMarineRef4(String marineRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineInstalment> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByContactEmail10(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineInstalment> findByContactEmail11(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineInstalment> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineInstalment> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineInstalment> findByContactEmail12(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, MARINE_REF, CANCELLED_FLAG, SURVEYOR_REF, EXPIRY_DATE FROM QNM.MARINE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
