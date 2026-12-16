/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoIncidentRepository - generated from the policy administration domain model; maintained by hand since 2013-04-15.
 */
package com.quenmoor.portal.cargo;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on cargo incident for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2014-02-04
 */
@Repository
public class CargoIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoIncident> MAPPER = (rs, row) -> {
        CargoIncident entity = new CargoIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public CargoIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<CargoIncident> findByCreatedBy(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<CargoIncident> findByCargoRef(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoIncident> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoIncident> findByInsuredName(String insuredName) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<CargoIncident> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByContactEmail(String contactEmail) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoIncident> findByCreatedBy4(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByCargoRef2(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByInsuredName2(String insuredName) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoIncident> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoIncident> findByCargoRef3(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoIncident> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoIncident> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoIncident> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoIncident> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoIncident> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoIncident> findByCargoRef4(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByCargoRef5(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByInsuredName3(String insuredName) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoIncident> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoIncident> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoIncident> findByIncidentNo4(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<CargoIncident> findByCreatedBy5(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoIncident> findByCreatedBy6(String createdBy) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoIncident> findByCargoRef6(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoIncident> findByCargoRef7(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByCargoRef8(String cargoRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoIncident> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoIncident> findByIncidentNo5(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<CargoIncident> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, CARGO_REF, VOYAGE_REF, APPROVED_FLAG, CONTACT_EMAIL FROM QNM.CARGO_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
