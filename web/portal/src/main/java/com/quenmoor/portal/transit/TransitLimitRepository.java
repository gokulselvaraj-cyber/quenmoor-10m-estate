/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitLimitRepository - generated from the policy administration domain model; maintained by hand since 2015-02-22.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads transit limit for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-09-20
 */
@Repository
public class TransitLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitLimit> MAPPER = (rs, row) -> {
        TransitLimit entity = new TransitLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public TransitLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitLimit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<TransitLimit> findByTransitRef(String transitRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLimit> findByTransitRef2(String transitRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLimit> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLimit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<TransitLimit> findByStatusCode(String statusCode) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitLimit> findByQuantity(int quantity) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitLimit> findByInsuredName(String insuredName) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitLimit> findByInsuredName2(String insuredName) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitLimit> findByTransitRef3(String transitRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLimit> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitLimit> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitLimit> findByQuantity2(int quantity) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitLimit> findByStatusCode2(String statusCode) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitLimit> findByStatusCode3(String statusCode) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<TransitLimit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitLimit> findByQuantity3(int quantity) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitLimit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitLimit> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitLimit> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLimit> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLimit> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitLimit> findByInsuredName3(String insuredName) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitLimit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitLimit> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitLimit> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitLimit> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitLimit> findByTransitRef4(String transitRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLimit> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLimit> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLimit> findByContactEmail(String contactEmail) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<TransitLimit> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitLimit> findByQuantity4(int quantity) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitLimit> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<TransitLimit> findByTransitRef5(String transitRef) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLimit> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitLimit> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLimit> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitLimit> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT LIMIT_NO, TRANSIT_REF, SETTLEMENT_DATE, SUM_INSURED, TREATY_REF FROM QNM.TRANSIT_LIMIT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
