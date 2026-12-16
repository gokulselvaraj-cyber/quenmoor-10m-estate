/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPortRepository - generated from the policy administration domain model; maintained by hand since 2005-05-24.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives fleet port once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2014-11-05
 */
@Repository
public class FleetPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetPort> MAPPER = (rs, row) -> {
        FleetPort entity = new FleetPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public FleetPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetPort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByFleetRef(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetPort> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByPerilCode(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByPerilCode2(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByFleetRef2(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetPort> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByFleetRef3(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByPerilCode3(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetPort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPort> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetPort> findByContactEmail(String contactEmail) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetPort> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPort> findByPerilCode4(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByPerilCode5(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByPerilCode6(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByFleetRef4(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPort> findByPortNo5(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByInsuredName4(String insuredName) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPort> findByFleetRef5(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetPort> findByPortNo6(String portNo) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<FleetPort> findByFleetRef6(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByInsuredName5(String insuredName) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetPort> findByFleetRef7(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByFleetRef8(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByFleetRef9(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByFleetRef10(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByPerilCode7(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<FleetPort> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetPort> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetPort> findByFleetRef11(String fleetRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetPort> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetPort> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetPort> findByPerilCode8(String perilCode) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<FleetPort> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetPort> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT PORT_NO, FLEET_REF, CONTACT_EMAIL, EXPIRY_DATE, PERIL_CODE FROM QNM.FLEET_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
