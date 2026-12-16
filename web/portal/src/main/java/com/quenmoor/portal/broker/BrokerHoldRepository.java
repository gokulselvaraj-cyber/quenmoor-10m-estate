/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerHoldRepository - generated from the policy administration domain model; maintained by hand since 2018-09-18.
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
 * Component that archives broker hold once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-04-01
 */
@Repository
public class BrokerHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerHold> MAPPER = (rs, row) -> {
        BrokerHold entity = new BrokerHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public BrokerHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerHold> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerHold> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByStatusCode(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByCargoClass(String cargoClass) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerHold> findByStatusCode2(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByStatusCode3(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByVoyageRef(String voyageRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerHold> findByCountryCode(String countryCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerHold> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerHold> findByVesselName(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByBrokerRef(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByRemarks(String remarks) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerHold> findByRemarks2(String remarks) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByHoldNo2(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerHold> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByHoldNo3(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByVesselName2(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerHold> findByHoldNo4(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByCountryCode2(String countryCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerHold> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerHold> findByHoldNo5(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByVesselName3(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerHold> findByRemarks3(String remarks) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerHold> findByHoldNo6(String holdNo) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<BrokerHold> findByStatusCode4(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByCountryCode3(String countryCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerHold> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerHold> findByCountryCode4(String countryCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerHold> findByVesselName4(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByVesselName5(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerHold> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerHold> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerHold> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerHold> findByCargoClass2(String cargoClass) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerHold> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByVesselName6(String vesselName) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerHold> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<BrokerHold> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerHold> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerHold> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerHold> findByCargoClass3(String cargoClass) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerHold> findByStatusCode5(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByCountryCode5(String countryCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerHold> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerHold> findByStatusCode6(String statusCode) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerHold> findByRemarks4(String remarks) {
        String sql = "SELECT HOLD_NO, BROKER_REF, TAX_AMOUNT, VOYAGE_REF, GROSS_AMOUNT FROM QNM.BROKER_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
