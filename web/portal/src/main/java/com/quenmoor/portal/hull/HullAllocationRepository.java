/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullAllocationRepository - generated from the policy administration domain model; maintained by hand since 2001-06-26.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles hull allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2021-03-21
 */
@Repository
public class HullAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullAllocation> MAPPER = (rs, row) -> {
        HullAllocation entity = new HullAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public HullAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<HullAllocation> findByCargoClass(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAllocation> findByPriority(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByInsuredName(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByQuantity(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByQuantity2(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByPriority2(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullAllocation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAllocation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullAllocation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullAllocation> findByPriority3(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullAllocation> findByCountryCode(String countryCode) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullAllocation> findByPriority4(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullAllocation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullAllocation> findByPriority5(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAllocation> findByInsuredName2(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByQuantity3(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAllocation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<HullAllocation> findByQuantity4(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByPriority6(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByQuantity5(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByInsuredName3(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByPriority7(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullAllocation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullAllocation> findByQuantity6(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<HullAllocation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullAllocation> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullAllocation> findByCountryCode2(String countryCode) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullAllocation> findByInsuredName4(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByCountryCode3(String countryCode) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullAllocation> findByHullRef(String hullRef) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAllocation> findByInsuredName5(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByHullRef2(String hullRef) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAllocation> findByQuantity7(int quantity) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullAllocation> findByHullRef3(String hullRef) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAllocation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullAllocation> findByInsuredName6(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByInsuredName7(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullAllocation> findByInsuredName8(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullAllocation> findByPriority8(int priority) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullAllocation> findByHullRef4(String hullRef) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullAllocation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullAllocation> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullAllocation> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullAllocation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, HULL_REF, NET_AMOUNT, RESERVE_AMOUNT, CARGO_CLASS FROM QNM.HULL_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
