/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySurveyorRepository - generated from the policy administration domain model; maintained by hand since 2000-12-09.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts liability surveyor for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2019-07-23
 */
@Repository
public class LiabilitySurveyorRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilitySurveyor> MAPPER = (rs, row) -> {
        LiabilitySurveyor entity = new LiabilitySurveyor();
        entity.setSurveyorNo(rs.getString("SURVEYOR_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public LiabilitySurveyorRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilitySurveyor> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySurveyor> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySurveyor> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySurveyor> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySurveyor> findByContainerCount(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilitySurveyor> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySurveyor> findByVesselName(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilitySurveyor> findBySurveyorNo(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<LiabilitySurveyor> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySurveyor> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySurveyor> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySurveyor> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySurveyor> findByVesselName2(String vesselName) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilitySurveyor> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySurveyor> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySurveyor> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findBySurveyorNo2(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<LiabilitySurveyor> findByContainerCount2(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilitySurveyor> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findByRemarks(String remarks) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<LiabilitySurveyor> findBySurveyorNo3(String surveyorNo) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_NO = ?";
        return jdbc.query(sql, MAPPER, surveyorNo);
    }

    public List<LiabilitySurveyor> findByContainerCount3(int containerCount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilitySurveyor> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySurveyor> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilitySurveyor> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilitySurveyor> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilitySurveyor> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySurveyor> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilitySurveyor> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<LiabilitySurveyor> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SURVEYOR_NO, LIABILITY_REF, APPROVED_FLAG, RESERVE_AMOUNT, SURVEYOR_REF FROM QNM.LIABILITY_SURVEYOR WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

}
