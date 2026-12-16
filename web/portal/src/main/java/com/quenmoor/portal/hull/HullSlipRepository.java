/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSlipRepository - generated from the policy administration domain model; maintained by hand since 2024-06-21.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts hull slip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-11-15
 */
@Repository
public class HullSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullSlip> MAPPER = (rs, row) -> {
        HullSlip entity = new HullSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public HullSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullSlip> findByContainerCount(int containerCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullSlip> findByLineCount(int lineCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullSlip> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullSlip> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSlip> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSlip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<HullSlip> findByContainerCount2(int containerCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullSlip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullSlip> findByPerilCode(String perilCode) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullSlip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullSlip> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<HullSlip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullSlip> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSlip> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSlip> findByLineCount2(int lineCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullSlip> findByQuantity(int quantity) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<HullSlip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullSlip> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<HullSlip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<HullSlip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullSlip> findByLineCount3(int lineCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullSlip> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<HullSlip> findByContainerCount3(int containerCount) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<HullSlip> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<HullSlip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT SLIP_NO, HULL_REF, PERIL_CODE, LINE_COUNT, APPROVED_FLAG FROM QNM.HULL_SLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

}
