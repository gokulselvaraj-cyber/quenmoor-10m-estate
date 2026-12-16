/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAllocationRepository - generated from the policy administration domain model; maintained by hand since 1997-07-04.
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
 * Component that posts transit allocation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2016-07-14
 */
@Repository
public class TransitAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitAllocation> MAPPER = (rs, row) -> {
        TransitAllocation entity = new TransitAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public TransitAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitAllocation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitAllocation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitAllocation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAllocation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitAllocation> findByTransitRef(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAllocation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAllocation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<TransitAllocation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitAllocation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAllocation> findByTransitRef2(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByTransitRef3(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAllocation> findByInsuredName(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitAllocation> findByTransitRef4(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitAllocation> findByCountryCode(String countryCode) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<TransitAllocation> findByTransitRef5(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByTransitRef6(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAllocation> findByTransitRef7(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByInsuredName2(String insuredName) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<TransitAllocation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitAllocation> findByTransitRef8(String transitRef) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitAllocation> findByCountryCode2(String countryCode) {
        String sql = "SELECT ALLOCATION_NO, TRANSIT_REF, INSURED_NAME, TREATY_REF, RATE_PCT FROM QNM.TRANSIT_ALLOCATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
