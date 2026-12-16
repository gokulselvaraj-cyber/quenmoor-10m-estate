/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCancellationRepository - generated from the policy administration domain model; maintained by hand since 1998-05-18.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves hull cancellation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2019-03-20
 */
@Repository
public class HullCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCancellation> MAPPER = (rs, row) -> {
        HullCancellation entity = new HullCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public HullCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCancellation> findByContactEmail(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<HullCancellation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCancellation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCancellation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCancellation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCancellation> findByPriority(int priority) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullCancellation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCancellation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<HullCancellation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullCancellation> findByCreatedBy(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCancellation> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCancellation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<HullCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCancellation> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCancellation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCancellation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCancellation> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCancellation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCancellation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCancellation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCancellation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCancellation> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCancellation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullCancellation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCancellation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<HullCancellation> findByPriority2(int priority) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullCancellation> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<HullCancellation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCancellation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<HullCancellation> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullCancellation> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCancellation> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCancellation> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCancellation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullCancellation> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByGrossWeightKg7(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullCancellation> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullCancellation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CANCELLATION_NO, HULL_REF, CONTACT_EMAIL, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.HULL_CANCELLATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
