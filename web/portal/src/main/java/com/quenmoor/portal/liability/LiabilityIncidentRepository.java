/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityIncidentRepository - generated from the policy administration domain model; maintained by hand since 2019-09-09.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches liability incident once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2014-01-23
 */
@Repository
public class LiabilityIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityIncident> MAPPER = (rs, row) -> {
        LiabilityIncident entity = new LiabilityIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public LiabilityIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityIncident> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByCargoClass(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityIncident> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityIncident> findByIncidentNo4(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityIncident> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityIncident> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityIncident> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityIncident> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityIncident> findByCreatedBy(String createdBy) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityIncident> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityIncident> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityIncident> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityIncident> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findByIncidentNo5(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityIncident> findByPriority(int priority) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityIncident> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityIncident> findByPriority2(int priority) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityIncident> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityIncident> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityIncident> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityIncident> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityIncident> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityIncident> findByCargoClass4(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityIncident> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityIncident> findByPriority3(int priority) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityIncident> findByCargoClass5(String cargoClass) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityIncident> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityIncident> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findByIncidentNo6(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<LiabilityIncident> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityIncident> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityIncident> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityIncident> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INCIDENT_NO, LIABILITY_REF, BROKER_REF, CARGO_CLASS, TREATY_REF FROM QNM.LIABILITY_INCIDENT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
