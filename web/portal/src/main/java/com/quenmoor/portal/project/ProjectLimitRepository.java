/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectLimitRepository - generated from the policy administration domain model; maintained by hand since 2019-03-21.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags project limit for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2019-09-03
 */
@Repository
public class ProjectLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ProjectLimit> MAPPER = (rs, row) -> {
        ProjectLimit entity = new ProjectLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setProjectRef(rs.getString("PROJECT_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public ProjectLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ProjectLimit> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByLineCount(int lineCount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLimit> findByLineCount2(int lineCount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLimit> findByLineCount3(int lineCount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLimit> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByPriority(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLimit> findByPriority2(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByLineCount4(int lineCount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLimit> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByPriority3(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLimit> findByPriority4(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLimit> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLimit> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByPriority5(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByLimitNo3(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByProjectRef(String projectRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLimit> findByPriority6(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByLimitNo4(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLimit> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByProjectRef2(String projectRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLimit> findByLimitNo5(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByLimitNo6(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ProjectLimit> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByPriority7(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByReserveAmount7(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByReserveAmount8(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findByLineCount5(int lineCount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ProjectLimit> findByProjectRef3(String projectRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

    public List<ProjectLimit> findByPriority8(int priority) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ProjectLimit> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByReserveAmount9(BigDecimal reserveAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ProjectLimit> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ProjectLimit> findByLimitNo7(String limitNo) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<ProjectLimit> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ProjectLimit> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ProjectLimit> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ProjectLimit> findByProjectRef4(String projectRef) {
        String sql = "SELECT LIMIT_NO, PROJECT_REF, LINE_COUNT, PRIORITY, CANCELLED_FLAG FROM QNM.PROJECT_LIMIT WHERE PROJECT_REF = ?";
        return jdbc.query(sql, MAPPER, projectRef);
    }

}
