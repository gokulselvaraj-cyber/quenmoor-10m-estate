/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectVesselRepository - generated from the policy administration domain model; maintained by hand since 2000-10-05.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates project vessel once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2012-09-21
 */
@Repository
public class ProjectVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectVessel> MAPPER = (rs, row) -> {
        ProjectVessel entity = new ProjectVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public ProjectVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectVessel> findByPriority(int priority) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectVessel> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectVessel> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectVessel> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ProjectVessel> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectVessel> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectVessel> findByLineCount(int lineCount) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectVessel> findByLineCount2(int lineCount) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectVessel> findByLineCount3(int lineCount) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectVessel> findByQuantity(int quantity) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectVessel> findByBrokerRef(String brokerRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectVessel> findByCreatedBy(String createdBy) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectVessel> findByCountryCode(String countryCode) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectVessel> findByCountryCode2(String countryCode) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectVessel> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectVessel> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectVessel> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectVessel> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectVessel> findByCountryCode3(String countryCode) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ProjectVessel> findByQuantity2(int quantity) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ProjectVessel> findByPriority2(int priority) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectVessel> findByCreatedBy2(String createdBy) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ProjectVessel> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ProjectVessel> findByPriority3(int priority) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<ProjectVessel> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectVessel> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ProjectVessel> findByCreatedBy3(String createdBy) {
        String sql = "SELECT VESSEL_NO, PROJECT_REF, SURVEYOR_REF, PRIORITY, PORT_OF_LOADING FROM QNM.PROJECT_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
