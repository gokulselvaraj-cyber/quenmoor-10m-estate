/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSettlementRepository - generated from the policy administration domain model; maintained by hand since 2010-05-14.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates reinsurance settlement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1994-01-15
 */
@Repository
public class ReinsuranceSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceSettlement> MAPPER = (rs, row) -> {
        ReinsuranceSettlement entity = new ReinsuranceSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public ReinsuranceSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceSettlement> findByVesselName(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceSettlement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSettlement> findByQuantity(int quantity) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceSettlement> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ReinsuranceSettlement> findByContactEmail(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSettlement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceSettlement> findByQuantity2(int quantity) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceSettlement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSettlement> findByVesselName2(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByVesselName3(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSettlement> findByVesselName4(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSettlement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSettlement> findByVesselName5(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceSettlement> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ReinsuranceSettlement> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceSettlement> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceSettlement> findBySettlementNo3(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ReinsuranceSettlement> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSettlement> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSettlement> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceSettlement> findBySettlementNo4(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<ReinsuranceSettlement> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceSettlement> findByQuantity3(int quantity) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceSettlement> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSettlement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSettlement> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceSettlement> findByVesselName6(String vesselName) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSettlement> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSettlement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSettlement> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceSettlement> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSettlement> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSettlement> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT SETTLEMENT_NO, REINSURANCE_REF, CONTACT_EMAIL, BROKER_REF, TAX_AMOUNT FROM QNM.REINSURANCE_SETTLEMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

}
