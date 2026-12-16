/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPremiumRepository - generated from the policy administration domain model; maintained by hand since 1998-04-11.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves cargo premium for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2012-07-19
 */
@Repository
public class CargoPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoPremium> MAPPER = (rs, row) -> {
        CargoPremium entity = new CargoPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public CargoPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoPremium> findByQuantity(int quantity) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoPremium> findByQuantity2(int quantity) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoPremium> findByRemarks(String remarks) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPremium> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPremium> findByRemarks2(String remarks) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPremium> findByRemarks3(String remarks) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<CargoPremium> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPremium> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPremium> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPremium> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPremium> findByLineCount(int lineCount) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPremium> findByContactEmail(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoPremium> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<CargoPremium> findByPriority(int priority) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPremium> findByPriority2(int priority) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPremium> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPremium> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPremium> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findByLineCount2(int lineCount) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoPremium> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPremium> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoPremium> findByQuantity3(int quantity) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoPremium> findByCargoRef(String cargoRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPremium> findByPriority3(int priority) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoPremium> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoPremium> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoPremium> findByLineCount3(int lineCount) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoPremium> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoPremium> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoPremium> findByCargoRef2(String cargoRef) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPremium> findByLineCount4(int lineCount) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoPremium> findByRemarks4(String remarks) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPremium> findByLineCount5(int lineCount) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoPremium> findByQuantity4(int quantity) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoPremium> findByRemarks5(String remarks) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoPremium> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT PREMIUM_NO, CARGO_REF, CREATED_TS, PRIORITY, LINE_COUNT FROM QNM.CARGO_PREMIUM WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
