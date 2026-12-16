/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCertificateRepository - generated from the policy administration domain model; maintained by hand since 2021-03-23.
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
 * Component that screens liability certificate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2011-03-05
 */
@Repository
public class LiabilityCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityCertificate> MAPPER = (rs, row) -> {
        LiabilityCertificate entity = new LiabilityCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public LiabilityCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityCertificate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCertificate> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<LiabilityCertificate> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCertificate> findByContainerCount(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityCertificate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCertificate> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCertificate> findByContainerCount2(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityCertificate> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCertificate> findByVesselName(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityCertificate> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCertificate> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCertificate> findByStatusCode(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCertificate> findByVesselName2(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<LiabilityCertificate> findByStatusCode2(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCertificate> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCertificate> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCertificate> findByCreatedBy(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCertificate> findByPriority3(int priority) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCertificate> findByPriority4(int priority) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCertificate> findByVesselName3(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<LiabilityCertificate> findByVesselName4(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityCertificate> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCertificate> findByPriority5(int priority) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityCertificate> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityCertificate> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCertificate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCertificate> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityCertificate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCertificate> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityCertificate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityCertificate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityCertificate> findByStatusCode3(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityCertificate> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityCertificate> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, LIABILITY_REF, STATUS_CODE, DEDUCTIBLE_AMOUNT, TREATY_REF FROM QNM.LIABILITY_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
