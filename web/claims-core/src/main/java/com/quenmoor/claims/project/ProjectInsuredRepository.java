/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInsuredRepository - generated from the policy administration domain model; maintained by hand since 2009-09-27.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates project insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-05-28
 */
@Repository
public class ProjectInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectInsured> MAPPER = (rs, row) -> {
        ProjectInsured entity = new ProjectInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public ProjectInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectInsured> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectInsured> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByProjectRef(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInsured> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectInsured> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByProjectRef2(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByProjectRef3(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInsured> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectInsured> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByContactEmail5(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByInsuredNo3(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectInsured> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByProjectRef4(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByProjectRef5(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByInsuredNo4(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByInsuredNo5(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByInsuredNo6(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByInsuredNo7(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByInsuredNo8(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByProjectRef6(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectInsured> findByProjectRef7(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByContactEmail6(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByInsuredNo9(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByCargoClass4(String cargoClass) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectInsured> findByContactEmail7(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByProjectRef8(String projectRef) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectInsured> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ProjectInsured> findByContactEmail8(String contactEmail) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectInsured> findByInsuredNo10(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<ProjectInsured> findByCargoClass5(String cargoClass) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ProjectInsured> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectInsured> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ProjectInsured> findByInsuredNo11(String insuredNo) {
        String sql = "SELECT INSURED_NO, PROJECT_REF, PORT_OF_DISCHARGE, TAX_AMOUNT, BROKER_REF FROM QNM.PROJECT_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

}
