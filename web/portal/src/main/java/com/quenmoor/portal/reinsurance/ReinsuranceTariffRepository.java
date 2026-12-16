/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceTariffRepository - generated from the policy administration domain model; maintained by hand since 2004-05-11.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts reinsurance tariff for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2009-06-26
 */
@Repository
public class ReinsuranceTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceTariff> MAPPER = (rs, row) -> {
        ReinsuranceTariff entity = new ReinsuranceTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public ReinsuranceTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceTariff> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceTariff> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceTariff> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceTariff> findByContainerCount(int containerCount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceTariff> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceTariff> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceTariff> findByContainerCount2(int containerCount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceTariff> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceTariff> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceTariff> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceTariff> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceTariff> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<ReinsuranceTariff> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceTariff> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceTariff> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceTariff> findByContainerCount3(int containerCount) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceTariff> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceTariff> findByCreatedBy(String createdBy) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceTariff> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceTariff> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<ReinsuranceTariff> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT TARIFF_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, CONTACT_EMAIL FROM QNM.REINSURANCE_TARIFF WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
