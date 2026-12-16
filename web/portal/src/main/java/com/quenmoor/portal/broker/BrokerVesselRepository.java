/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerVesselRepository - generated from the policy administration domain model; maintained by hand since 2009-06-25.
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
 * Component that reports on broker vessel for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2002-07-25
 */
@Repository
public class BrokerVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerVessel> MAPPER = (rs, row) -> {
        BrokerVessel entity = new BrokerVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public BrokerVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerVessel> findByPriority(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByContactEmail(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVessel> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<BrokerVessel> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVessel> findByCargoClass(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVessel> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByPriority2(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<BrokerVessel> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByCargoClass2(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerVessel> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerVessel> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByCargoClass3(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVessel> findByVesselNo3(String vesselNo) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<BrokerVessel> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerVessel> findByCargoClass4(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByCargoClass5(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerVessel> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByCargoClass6(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByPriority3(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerVessel> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerVessel> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVessel> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerVessel> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByPriority4(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVessel> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerVessel> findByContactEmail4(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVessel> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVessel> findByPriority5(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByCargoClass7(String cargoClass) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerVessel> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerVessel> findByPriority6(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerVessel> findByContactEmail5(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerVessel> findByEffectiveDate10(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByEffectiveDate11(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByEffectiveDate12(LocalDate effectiveDate) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerVessel> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerVessel> findByPriority7(int priority) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerVessel> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerVessel> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerVessel> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerVessel> findByVesselNo4(String vesselNo) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<BrokerVessel> findByVesselNo5(String vesselNo) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<BrokerVessel> findByContactEmail6(String contactEmail) {
        String sql = "SELECT VESSEL_NO, BROKER_REF, CURRENCY_CODE, EFFECTIVE_DATE, UPDATED_TS FROM QNM.BROKER_VESSEL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
