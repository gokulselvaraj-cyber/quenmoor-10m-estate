/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRetrocessionRepository - generated from the policy administration domain model; maintained by hand since 2012-12-22.
 */
package com.quenmoor.portal.fleet;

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
 * Component that allocates fleet retrocession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-01-16
 */
@Repository
public class FleetRetrocessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetRetrocession> MAPPER = (rs, row) -> {
        FleetRetrocession entity = new FleetRetrocession();
        entity.setRetrocessionNo(rs.getString("RETROCESSION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public FleetRetrocessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetRetrocession> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRetrocession> findByRetrocessionNo(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetRetrocession> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetRetrocession> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetRetrocession> findByRetrocessionNo2(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByQuantity(int quantity) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetRetrocession> findByRetrocessionNo3(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByRetrocessionNo4(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByRetrocessionNo5(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetRetrocession> findByFleetRef(String fleetRef) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRetrocession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetRetrocession> findByFleetRef2(String fleetRef) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetRetrocession> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetRetrocession> findByInsuredName(String insuredName) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetRetrocession> findByRetrocessionNo6(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

    public List<FleetRetrocession> findByRetrocessionNo7(String retrocessionNo) {
        String sql = "SELECT RETROCESSION_NO, FLEET_REF, COUNTRY_CODE, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.FLEET_RETROCESSION WHERE RETROCESSION_NO = ?";
        return jdbc.query(sql, MAPPER, retrocessionNo);
    }

}
