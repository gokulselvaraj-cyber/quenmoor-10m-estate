/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreSurveyorRepository - generated from the policy administration domain model; maintained by hand since 2011-08-16.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags offshore surveyor for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-11-04
 */
@Repository
public class OffshoreSurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreSurveyor> MAPPER = (rs, row) -> {
        OffshoreSurveyor entity = new OffshoreSurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public OffshoreSurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreSurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<OffshoreSurveyor> findByInsuredName(String insuredName) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreSurveyor> findByContainerCount(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreSurveyor> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreSurveyor> findByCargoClass(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreSurveyor> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreSurveyor> findByCreatedBy(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreSurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<OffshoreSurveyor> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreSurveyor> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreSurveyor> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreSurveyor> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSurveyor> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreSurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<OffshoreSurveyor> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreSurveyor> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SURVEYOR_NO, OFFSHORE_REF, LINE_COUNT, CONTAINER_COUNT, PORT_OF_DISCHARGE FROM QNM.OFFSHORE_SURVEYOR WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
