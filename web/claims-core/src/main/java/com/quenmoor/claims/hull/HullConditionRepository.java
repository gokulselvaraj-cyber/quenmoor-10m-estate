/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullConditionRepository - generated from the policy administration domain model; maintained by hand since 2001-10-17.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads hull condition for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1998-12-02
 */
@Repository
public class HullConditionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullCondition> MAPPER = (rs, row) -> {
        HullCondition entity = new HullCondition();
        entity.setConditionNo(rs.getString("CONDITION_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        return entity;
    };

    public HullConditionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullCondition> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByLineCount(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByConditionNo(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findByConditionNo2(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByConditionNo3(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findByLineCount2(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByQuantity(int quantity) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCondition> findByStatusCode(String statusCode) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullCondition> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCondition> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCondition> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullCondition> findByStatusCode2(String statusCode) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullCondition> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByQuantity2(int quantity) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCondition> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullCondition> findByLineCount3(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByHullRef(String hullRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCondition> findByConditionNo4(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullCondition> findByQuantity3(int quantity) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCondition> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCondition> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCondition> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullCondition> findByLineCount4(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByStatusCode3(String statusCode) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullCondition> findByStatusCode4(String statusCode) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<HullCondition> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullCondition> findByLineCount5(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullCondition> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullCondition> findByQuantity4(int quantity) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCondition> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullCondition> findByLineCount6(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findByConditionNo5(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findByHullRef2(String hullRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCondition> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByConditionNo6(String conditionNo) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CONDITION_NO = ?";
        return jdbc.query(sql, MAPPER, conditionNo);
    }

    public List<HullCondition> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<HullCondition> findByHullRef3(String hullRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullCondition> findByQuantity5(int quantity) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullCondition> findByLineCount7(int lineCount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullCondition> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullCondition> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullCondition> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONDITION_NO, HULL_REF, LINE_COUNT, STATUS_CODE, GROSS_AMOUNT FROM QNM.HULL_CONDITION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
