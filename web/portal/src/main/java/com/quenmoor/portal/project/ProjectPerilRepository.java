/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPerilRepository - generated from the policy administration domain model; maintained by hand since 2013-11-02.
 */
package com.quenmoor.portal.project;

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
 * Component that enriches project peril for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2009-04-21
 */
@Repository
public class ProjectPerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectPeril> MAPPER = (rs, row) -> {
        ProjectPeril entity = new ProjectPeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public ProjectPerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectPeril> findByContainerCount(int containerCount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectPeril> findByContactEmail(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectPeril> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByVesselName(String vesselName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPeril> findByProjectRef(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findByInsuredName(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ProjectPeril> findByVesselName2(String vesselName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPeril> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectPeril> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByContactEmail4(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByProjectRef2(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findByVesselName3(String vesselName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ProjectPeril> findByContactEmail5(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByInsuredName2(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByContainerCount2(int containerCount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectPeril> findByContactEmail6(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByInsuredName3(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectPeril> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectPeril> findByInsuredName4(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByInsuredName5(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByContactEmail7(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByContactEmail8(String contactEmail) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ProjectPeril> findByInsuredName6(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByProjectRef3(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByInsuredName7(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectPeril> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPeril> findByCurrencyCode10(String currencyCode) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ProjectPeril> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByProjectRef4(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectPeril> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ProjectPeril> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectPeril> findByProjectRef5(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ProjectPeril> findByContainerCount3(int containerCount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectPeril> findByContainerCount4(int containerCount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectPeril> findByProjectRef6(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectPeril> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectPeril> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ProjectPeril> findByInsuredName8(String insuredName) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ProjectPeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ProjectPeril> findByContainerCount5(int containerCount) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ProjectPeril> findByProjectRef7(String projectRef) {
        String sql = "SELECT PERIL_NO, PROJECT_REF, SETTLEMENT_DATE, CURRENCY_CODE, GROSS_WEIGHT_KG FROM QNM.PROJECT_PERIL WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

}
