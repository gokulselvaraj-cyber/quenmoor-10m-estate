/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandExposureRepository - generated from the policy administration domain model; maintained by hand since 2016-06-10.
 */
package com.quenmoor.claims.inland;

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
 * Component that allocates inland exposure after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-11-06
 */
@Repository
public class InlandExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandExposure> MAPPER = (rs, row) -> {
        InlandExposure entity = new InlandExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public InlandExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandExposure> findByContactEmail(String contactEmail) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandExposure> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandExposure> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandExposure> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandExposure> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandExposure> findByInlandRef(String inlandRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExposure> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandExposure> findByBrokerRef(String brokerRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExposure> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandExposure> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandExposure> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExposure> findByPerilCode3(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<InlandExposure> findByInlandRef2(String inlandRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExposure> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandExposure> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandExposure> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<InlandExposure> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandExposure> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandExposure> findByInlandRef3(String inlandRef) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandExposure> findByPerilCode4(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandExposure> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandExposure> findByPerilCode5(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, INLAND_REF, RESERVE_AMOUNT, CONTACT_EMAIL, SETTLEMENT_DATE FROM QNM.INLAND_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
