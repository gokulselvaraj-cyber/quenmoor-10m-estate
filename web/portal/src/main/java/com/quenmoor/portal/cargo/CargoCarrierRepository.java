/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCarrierRepository - generated from the policy administration domain model; maintained by hand since 2008-01-11.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves cargo carrier for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-09-02
 */
@Repository
public class CargoCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCarrier> MAPPER = (rs, row) -> {
        CargoCarrier entity = new CargoCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public CargoCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCarrier> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoCarrier> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoCarrier> findByPriority(int priority) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<CargoCarrier> findByPriority2(int priority) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCarrier> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCarrier> findByInsuredName(String insuredName) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCarrier> findByInsuredName2(String insuredName) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCarrier> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCarrier> findByCargoRef(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCarrier> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<CargoCarrier> findByRemarks(String remarks) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCarrier> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<CargoCarrier> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCarrier> findByInsuredName3(String insuredName) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCarrier> findByCarrierNo4(String carrierNo) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<CargoCarrier> findByCargoRef3(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCarrier> findByRemarks2(String remarks) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCarrier> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCarrier> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCarrier> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCarrier> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoCarrier> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCarrier> findByCargoClass(String cargoClass) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCarrier> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoCarrier> findByRemarks3(String remarks) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCarrier> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoCarrier> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoCarrier> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCarrier> findByCargoRef4(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoCarrier> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCarrier> findByInsuredName4(String insuredName) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoCarrier> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCarrier> findByCarrierNo5(String carrierNo) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<CargoCarrier> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCarrier> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCarrier> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoCarrier> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoCarrier> findByCargoRef5(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByRemarks4(String remarks) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCarrier> findByRemarks5(String remarks) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCarrier> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCarrier> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoCarrier> findByPriority3(int priority) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCarrier> findByCargoRef6(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCarrier> findByCargoRef7(String cargoRef) {
        String sql = "SELECT CARRIER_NO, CARGO_REF, CARGO_CLASS, DEDUCTIBLE_AMOUNT, TAX_AMOUNT FROM QNM.CARGO_CARRIER WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

}
