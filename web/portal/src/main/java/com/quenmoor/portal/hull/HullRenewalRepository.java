/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRenewalRepository - generated from the policy administration domain model; maintained by hand since 2021-12-20.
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
 * Component that validates hull renewal ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2016-09-08
 */
@Repository
public class HullRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullRenewal> MAPPER = (rs, row) -> {
        HullRenewal entity = new HullRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public HullRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullRenewal> findByInsuredName(String insuredName) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullRenewal> findByPriority(int priority) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRenewal> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullRenewal> findByHullRef(String hullRef) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRenewal> findByPriority2(int priority) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRenewal> findByCargoClass(String cargoClass) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullRenewal> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullRenewal> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullRenewal> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullRenewal> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<HullRenewal> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullRenewal> findByInsuredName2(String insuredName) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<HullRenewal> findByHullRef2(String hullRef) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRenewal> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<HullRenewal> findByPriority3(int priority) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRenewal> findByInsuredName3(String insuredName) {
        String sql = "SELECT RENEWAL_NO, HULL_REF, NET_AMOUNT, PRIORITY, INSURED_NAME FROM QNM.HULL_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
