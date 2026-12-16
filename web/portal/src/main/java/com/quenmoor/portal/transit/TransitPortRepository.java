/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPortRepository - generated from the policy administration domain model; maintained by hand since 2004-05-15.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on transit port after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2004-04-03
 */
@Repository
public class TransitPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitPort> MAPPER = (rs, row) -> {
        TransitPort entity = new TransitPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public TransitPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitPort> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPort> findByQuantity(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByTransitRef(String transitRef) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPort> findByPriority(int priority) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPort> findByCargoClass(String cargoClass) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPort> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPort> findByTransitRef2(String transitRef) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<TransitPort> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPort> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<TransitPort> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPort> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitPort> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<TransitPort> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPort> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitPort> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPort> findByQuantity2(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByTransitRef3(String transitRef) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPort> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitPort> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<TransitPort> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitPort> findByQuantity3(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<TransitPort> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPort> findByQuantity4(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPort> findByTransitRef4(String transitRef) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPort> findByPriority2(int priority) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitPort> findByQuantity5(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByQuantity6(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByQuantity7(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByTransitRef5(String transitRef) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitPort> findByQuantity8(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitPort> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitPort> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitPort> findByQuantity9(int quantity) {
        String sql = "SELECT PORT_NO, TRANSIT_REF, CARGO_CLASS, CURRENCY_CODE, SUM_INSURED FROM QNM.TRANSIT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
