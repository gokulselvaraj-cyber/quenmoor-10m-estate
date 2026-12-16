/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandHoldRepository - generated from the policy administration domain model; maintained by hand since 2024-01-21.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates inland hold for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2002-03-08
 */
@Repository
public class InlandHoldRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandHold> MAPPER = (rs, row) -> {
        InlandHold entity = new InlandHold();
        entity.setHoldNo(rs.getString("HOLD_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public InlandHoldRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandHold> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandHold> findByRemarks(String remarks) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandHold> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandHold> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandHold> findByCreatedBy(String createdBy) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandHold> findByHoldNo(String holdNo) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE HOLD_NO = ?";
        return jdbc.query(sql, MAPPER, holdNo);
    }

    public List<InlandHold> findByCreatedBy2(String createdBy) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandHold> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandHold> findByInsuredName(String insuredName) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandHold> findByInlandRef(String inlandRef) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandHold> findByInsuredName2(String insuredName) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandHold> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandHold> findByInsuredName3(String insuredName) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandHold> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandHold> findByInsuredName4(String insuredName) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandHold> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandHold> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT HOLD_NO, INLAND_REF, PORT_OF_DISCHARGE, SURVEYOR_REF, DEDUCTIBLE_AMOUNT FROM QNM.INLAND_HOLD WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
