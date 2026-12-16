/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLineslipRepository - generated from the policy administration domain model; maintained by hand since 1998-05-01.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles marine lineslip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2018-02-04
 */
@Repository
public class MarineLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineLineslip> MAPPER = (rs, row) -> {
        MarineLineslip entity = new MarineLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public MarineLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineLineslip> findByMarineRef(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findByLineCount(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineLineslip> findByMarineRef2(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findByRemarks(String remarks) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLineslip> findByContainerCount(int containerCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineLineslip> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineLineslip> findByContainerCount2(int containerCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineLineslip> findByLineCount2(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findByLineCount3(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<MarineLineslip> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineLineslip> findByLineCount4(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineLineslip> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineLineslip> findByRemarks2(String remarks) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLineslip> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineLineslip> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findByPriority(int priority) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<MarineLineslip> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<MarineLineslip> findByMarineRef3(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findByContainerCount3(int containerCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineLineslip> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findByPriority2(int priority) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineLineslip> findByMarineRef4(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findByPriority3(int priority) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineLineslip> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findByMarineRef5(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findByLineCount5(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByRemarks3(String remarks) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLineslip> findBySurveyorRef7(String surveyorRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<MarineLineslip> findByLineCount6(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByContainerCount4(int containerCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineLineslip> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineLineslip> findByRemarks4(String remarks) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLineslip> findByMarineRef6(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findByLineCount7(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findByLineCount8(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByRemarks5(String remarks) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLineslip> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLineslip> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineLineslip> findByLineCount9(int lineCount) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineLineslip> findByPriority4(int priority) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineLineslip> findByMarineRef7(String marineRef) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLineslip> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, MARINE_REF, LINE_COUNT, REMARKS, SURVEYOR_REF FROM QNM.MARINE_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
