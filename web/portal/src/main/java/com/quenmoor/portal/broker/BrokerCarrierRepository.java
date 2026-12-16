/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCarrierRepository - generated from the policy administration domain model; maintained by hand since 1997-05-02.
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
 * Component that posts broker carrier when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-01-15
 */
@Repository
public class BrokerCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCarrier> MAPPER = (rs, row) -> {
        BrokerCarrier entity = new BrokerCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public BrokerCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCarrier> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCarrier> findByContactEmail(String contactEmail) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCarrier> findByVesselName(String vesselName) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCarrier> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<BrokerCarrier> findByCreatedBy(String createdBy) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCarrier> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCarrier> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCarrier> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<BrokerCarrier> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCarrier> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCarrier> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCarrier> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCarrier> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCarrier> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCarrier> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerCarrier> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCarrier> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerCarrier> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerCarrier> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCarrier> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCarrier> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCarrier> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCarrier> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCarrier> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCarrier> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCarrier> findByVesselName2(String vesselName) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCarrier> findByVesselName3(String vesselName) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCarrier> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCarrier> findByVesselName4(String vesselName) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerCarrier> findByCarrierNo3(String carrierNo) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<BrokerCarrier> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCarrier> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCarrier> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCarrier> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerCarrier> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCarrier> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerCarrier> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CARRIER_NO, BROKER_REF, CONTACT_EMAIL, EFFECTIVE_DATE, DEDUCTIBLE_AMOUNT FROM QNM.BROKER_CARRIER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
