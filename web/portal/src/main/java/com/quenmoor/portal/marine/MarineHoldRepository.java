/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineHoldRepository - generated from the policy administration domain model; maintained by hand since 2024-08-18.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts marine hold for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-05-21
 */
@Repository
public class MarineHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineHold> MAPPER = (rs, row) -> {
        MarineHold entity = new MarineHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public MarineHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineHold> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineHold> findByTreatyRef(String treatyRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineHold> findByMarineRef(String marineRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineHold> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineHold> findByCreatedBy(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineHold> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<MarineHold> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineHold> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineHold> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<MarineHold> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineHold> findByMarineRef2(String marineRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineHold> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineHold> findByCreatedBy2(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineHold> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineHold> findByPerilCode(String perilCode) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineHold> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineHold> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineHold> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineHold> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineHold> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineHold> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineHold> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineHold> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineHold> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineHold> findByMarineRef3(String marineRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineHold> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findByPerilCode2(String perilCode) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineHold> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findByCreatedBy3(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineHold> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineHold> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findByCreatedBy4(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineHold> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineHold> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineHold> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineHold> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineHold> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineHold> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineHold> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineHold> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineHold> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineHold> findByMarineRef4(String marineRef) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineHold> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineHold> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineHold> findByPerilCode3(String perilCode) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineHold> findByCreatedBy5(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineHold> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineHold> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineHold> findByCreatedBy6(String createdBy) {
        String sql = "SELECT HOLD_NO, MARINE_REF, PERIL_CODE, SURVEYOR_REF, CANCELLED_FLAG FROM QNM.MARINE_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
