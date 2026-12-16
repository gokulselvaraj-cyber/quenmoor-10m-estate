/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerTreatyRepository - generated from the policy administration domain model; maintained by hand since 2003-05-27.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates broker treaty before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2015-07-01
 */
@Repository
public class BrokerTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerTreaty> MAPPER = (rs, row) -> {
        BrokerTreaty entity = new BrokerTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public BrokerTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerTreaty> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerTreaty> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerTreaty> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerTreaty> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerTreaty> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerTreaty> findByCreatedBy(String createdBy) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerTreaty> findByCreatedBy2(String createdBy) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerTreaty> findByCreatedBy3(String createdBy) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerTreaty> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerTreaty> findByVesselName(String vesselName) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerTreaty> findByVesselName2(String vesselName) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<BrokerTreaty> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerTreaty> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT TREATY_NO, BROKER_REF, CREATED_BY, SURVEYOR_REF, CREATED_TS FROM QNM.BROKER_TREATY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
