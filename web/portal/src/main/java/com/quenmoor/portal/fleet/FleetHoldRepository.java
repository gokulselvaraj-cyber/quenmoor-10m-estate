/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetHoldRepository - generated from the policy administration domain model; maintained by hand since 2006-09-14.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses fleet hold when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2011-03-10
 */
@Repository
public class FleetHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetHold> MAPPER = (rs, row) -> {
        FleetHold entity = new FleetHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public FleetHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetHold> findByCargoClass(String cargoClass) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetHold> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findByPriority(int priority) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetHold> findByFleetRef(String fleetRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetHold> findByInsuredName(String insuredName) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetHold> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetHold> findByFleetRef2(String fleetRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetHold> findByCreatedBy(String createdBy) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetHold> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findByContactEmail(String contactEmail) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetHold> findByContactEmail2(String contactEmail) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetHold> findByPriority2(int priority) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetHold> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetHold> findByTreatyRef(String treatyRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetHold> findByCreatedBy2(String createdBy) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetHold> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetHold> findByCargoClass2(String cargoClass) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetHold> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findByLineCount(int lineCount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetHold> findByFleetRef3(String fleetRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetHold> findByFleetRef4(String fleetRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetHold> findByCreatedBy3(String createdBy) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<FleetHold> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetHold> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetHold> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetHold> findByCargoClass3(String cargoClass) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetHold> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<FleetHold> findByInsuredName2(String insuredName) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetHold> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetHold> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetHold> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetHold> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<FleetHold> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<FleetHold> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetHold> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetHold> findByCargoClass4(String cargoClass) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetHold> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetHold> findByCargoClass5(String cargoClass) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetHold> findByLineCount2(int lineCount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetHold> findByPriority3(int priority) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<FleetHold> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetHold> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetHold> findByInsuredName3(String insuredName) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetHold> findByHoldNo3(String holdNo) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<FleetHold> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetHold> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT HOLD_NO, FLEET_REF, TAX_AMOUNT, LIEN_FLAG, CARGO_CLASS FROM QNM.FLEET_HOLD WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
