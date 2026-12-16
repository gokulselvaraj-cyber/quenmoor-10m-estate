/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRecoveryRepository - generated from the policy administration domain model; maintained by hand since 1998-06-02.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches hull recovery for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-03-17
 */
@Repository
public class HullRecoveryRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullRecovery> MAPPER = (rs, row) -> {
        HullRecovery entity = new HullRecovery();
        entity.setRecoveryNo(rs.getString("RECOVERY_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public HullRecoveryRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullRecovery> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullRecovery> findByPriority(int priority) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRecovery> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullRecovery> findByPerilCode(String perilCode) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<HullRecovery> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<HullRecovery> findByCountryCode(String countryCode) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<HullRecovery> findByRecoveryNo(String recoveryNo) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE RECOVERY_NO = ?";
        return jdbc.query(sql, MAPPER, recoveryNo);
    }

    public List<HullRecovery> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<HullRecovery> findByHullRef(String hullRef) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRecovery> findByPriority2(int priority) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullRecovery> findByHullRef2(String hullRef) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullRecovery> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT RECOVERY_NO, HULL_REF, STATUS_CODE, PERIL_CODE, RATE_PCT FROM QNM.HULL_RECOVERY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

}
