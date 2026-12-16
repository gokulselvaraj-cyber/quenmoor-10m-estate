/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPerilRepository - generated from the policy administration domain model; maintained by hand since 2007-11-10.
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
 * Component that reverses fleet peril for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-01-05
 */
@Repository
public class FleetPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetPeril> MAPPER = (rs, row) -> {
        FleetPeril entity = new FleetPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public FleetPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetPeril> findByPerilCode(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findByFleetRef(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetPeril> findByFleetRef2(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findByPerilCode2(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByPerilCode3(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByInsuredName(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByPerilCode4(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByPerilCode5(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByRemarks(String remarks) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPeril> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<FleetPeril> findByInsuredName2(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByInsuredName3(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByPerilCode6(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPeril> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPeril> findByFleetRef3(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<FleetPeril> findByRemarks2(String remarks) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPeril> findByPerilCode7(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByRemarks3(String remarks) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<FleetPeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<FleetPeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<FleetPeril> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findByPerilCode8(String perilCode) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPeril> findByInsuredName4(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByFleetRef4(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findByFleetRef5(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetPeril> findByInsuredName5(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByFleetRef6(String fleetRef) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPeril> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetPeril> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetPeril> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetPeril> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetPeril> findByInsuredName6(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByInsuredName7(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByPerilNo5(String perilNo) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<FleetPeril> findByInsuredName8(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetPeril> findByInsuredName9(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPeril> findByInsuredName10(String insuredName) {
        String sql = "SELECT PERIL_NO, FLEET_REF, INSURED_NAME, PERIL_CODE, TAX_AMOUNT FROM QNM.FLEET_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
