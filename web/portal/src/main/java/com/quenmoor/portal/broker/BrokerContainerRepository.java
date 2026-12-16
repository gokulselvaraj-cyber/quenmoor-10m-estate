/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerContainerRepository - generated from the policy administration domain model; maintained by hand since 2000-02-11.
 */
package com.quenmoor.portal.broker;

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
 * Component that posts broker container before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1999-05-18
 */
@Repository
public class BrokerContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerContainer> MAPPER = (rs, row) -> {
        BrokerContainer entity = new BrokerContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public BrokerContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerContainer> findByContactEmail(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByInsuredName(String insuredName) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerContainer> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerContainer> findByCargoClass(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerContainer> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerContainer> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<BrokerContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<BrokerContainer> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerContainer> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByContainerNo3(String containerNo) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<BrokerContainer> findByInsuredName2(String insuredName) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerContainer> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerContainer> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerContainer> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerContainer> findByPriority(int priority) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerContainer> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerContainer> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerContainer> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByInsuredName3(String insuredName) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerContainer> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerContainer> findByInsuredName4(String insuredName) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerContainer> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerContainer> findByRatePct8(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerContainer> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerContainer> findByContactEmail7(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerContainer> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerContainer> findByRatePct9(BigDecimal ratePct) {
        String sql = "SELECT CONTAINER_NO, BROKER_REF, CONTACT_EMAIL, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_CONTAINER WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
