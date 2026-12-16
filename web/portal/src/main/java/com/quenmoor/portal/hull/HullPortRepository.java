/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPortRepository - generated from the policy administration domain model; maintained by hand since 2018-05-08.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts hull port ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2009-06-06
 */
@Repository
public class HullPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullPort> MAPPER = (rs, row) -> {
        HullPort entity = new HullPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public HullPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullPort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPort> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullPort> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPort> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPort> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullPort> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPort> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPort> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullPort> findByPriority(int priority) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPort> findByPriority2(int priority) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPort> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullPort> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPort> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPort> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullPort> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullPort> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullPort> findByHullRef(String hullRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPort> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullPort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByCargoClass(String cargoClass) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullPort> findByPortNo5(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullPort> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullPort> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullPort> findByPriority3(int priority) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPort> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullPort> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullPort> findByHullRef2(String hullRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPort> findByPortNo6(String portNo) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<HullPort> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullPort> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullPort> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullPort> findByRemarks(String remarks) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullPort> findByHullRef3(String hullRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPort> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<HullPort> findByHullRef4(String hullRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPort> findByPriority4(int priority) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullPort> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<HullPort> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullPort> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<HullPort> findByHullRef5(String hullRef) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullPort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, HULL_REF, GROSS_AMOUNT, CURRENCY_CODE, CARGO_CLASS FROM QNM.HULL_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
