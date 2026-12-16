/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandBinderRepository - generated from the policy administration domain model; maintained by hand since 2025-02-08.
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
 * Component that re-rates inland binder for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-08-06
 */
@Repository
public class InlandBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandBinder> MAPPER = (rs, row) -> {
        InlandBinder entity = new InlandBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public InlandBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandBinder> findByPriority(int priority) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandBinder> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandBinder> findByVesselName(String vesselName) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<InlandBinder> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandBinder> findByInlandRef(String inlandRef) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandBinder> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandBinder> findByPerilCode(String perilCode) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandBinder> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandBinder> findByPriority2(int priority) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandBinder> findByPerilCode2(String perilCode) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandBinder> findByPerilCode3(String perilCode) {
        String sql = "SELECT BINDER_NO, INLAND_REF, VESSEL_NAME, PRIORITY, PERIL_CODE FROM QNM.INLAND_BINDER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
