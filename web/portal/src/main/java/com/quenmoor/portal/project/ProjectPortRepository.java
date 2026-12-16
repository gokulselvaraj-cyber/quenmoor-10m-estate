/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPortRepository - generated from the policy administration domain model; maintained by hand since 2021-11-03.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens project port when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2013-09-11
 */
@Repository
public class ProjectPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectPort> MAPPER = (rs, row) -> {
        ProjectPort entity = new ProjectPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public ProjectPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectPort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectPort> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPort> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectPort> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPort> findByRemarks(String remarks) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectPort> findByProjectRef(String projectRef) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ProjectPort> findByCountryCode(String countryCode) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectPort> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectPort> findByRemarks2(String remarks) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ProjectPort> findByCountryCode2(String countryCode) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectPort> findByTreatyRef(String treatyRef) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ProjectPort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPort> findByCountryCode3(String countryCode) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectPort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPort> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectPort> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectPort> findByCountryCode4(String countryCode) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectPort> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectPort> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectPort> findByQuantity(int quantity) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectPort> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ProjectPort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, PROJECT_REF, PRIORITY, BROKER_REF, EFFECTIVE_DATE FROM QNM.PROJECT_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
