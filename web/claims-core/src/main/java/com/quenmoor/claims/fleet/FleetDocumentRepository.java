/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDocumentRepository - generated from the policy administration domain model; maintained by hand since 2023-08-02.
 */
package com.quenmoor.claims.fleet;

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
 * Component that reconciles fleet document before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2010-04-11
 */
@Repository
public class FleetDocumentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetDocument> MAPPER = (rs, row) -> {
        FleetDocument entity = new FleetDocument();
        entity.setDocumentNo(rs.getString("DOCUMENT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public FleetDocumentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetDocument> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByFleetRef(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByFleetRef2(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByFleetRef3(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByFleetRef4(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByFleetRef5(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetDocument> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetDocument> findByFleetRef6(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetDocument> findByFleetRef7(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByDocumentNo(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<FleetDocument> findByVesselName(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDocument> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetDocument> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDocument> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDocument> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByVesselName2(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDocument> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetDocument> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByDocumentNo2(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<FleetDocument> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetDocument> findByLineCount(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDocument> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDocument> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetDocument> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetDocument> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDocument> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetDocument> findByFleetRef8(String fleetRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetDocument> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByDocumentNo3(String documentNo) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DOCUMENT_NO = ?";
        return jdbc.query(sql, MAPPER, documentNo);
    }

    public List<FleetDocument> findByCountryCode(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetDocument> findByCountryCode2(String countryCode) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetDocument> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetDocument> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByLineCount2(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDocument> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetDocument> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDocument> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDocument> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetDocument> findByLineCount3(int lineCount) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetDocument> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetDocument> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetDocument> findByVesselName3(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDocument> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<FleetDocument> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDocument> findByCreatedBy(String createdBy) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetDocument> findByVesselName4(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetDocument> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetDocument> findByVesselName5(String vesselName) {
        String sql = "SELECT DOCUMENT_NO, FLEET_REF, LINE_COUNT, SURVEYOR_REF, VESSEL_NAME FROM QNM.FLEET_DOCUMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

}
