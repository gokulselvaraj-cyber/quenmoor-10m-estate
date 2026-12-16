/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCertificateRepository - generated from the policy administration domain model; maintained by hand since 1998-03-07.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates offshore certificate when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-04-07
 */
@Repository
public class OffshoreCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCertificate> MAPPER = (rs, row) -> {
        OffshoreCertificate entity = new OffshoreCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public OffshoreCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCertificate> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreCertificate> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreCertificate> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByVesselName(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreCertificate> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCertificate> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCertificate> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByVesselName2(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCertificate> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreCertificate> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreCertificate> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCertificate> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreCertificate> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByVesselName3(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByVesselName4(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreCertificate> findByCargoClass(String cargoClass) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCertificate> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreCertificate> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<OffshoreCertificate> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCertificate> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<OffshoreCertificate> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreCertificate> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreCertificate> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreCertificate> findByVesselName5(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByVesselName6(String vesselName) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreCertificate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreCertificate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreCertificate> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CERTIFICATE_NO, OFFSHORE_REF, BROKER_REF, TAX_AMOUNT, VESSEL_NAME FROM QNM.OFFSHORE_CERTIFICATE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
