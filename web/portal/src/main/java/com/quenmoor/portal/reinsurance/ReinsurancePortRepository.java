/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePortRepository - generated from the policy administration domain model; maintained by hand since 2016-02-26.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates reinsurance port for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1997-04-24
 */
@Repository
public class ReinsurancePortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsurancePort> MAPPER = (rs, row) -> {
        ReinsurancePort entity = new ReinsurancePort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public ReinsurancePortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsurancePort> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsurancePort> findByCargoClass(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ReinsurancePort> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePort> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsurancePort> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsurancePort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ReinsurancePort> findByStatusCode(String statusCode) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsurancePort> findByStatusCode2(String statusCode) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsurancePort> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePort> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePort> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsurancePort> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsurancePort> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePort> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePort> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePort> findByCargoClass6(String cargoClass) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsurancePort> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePort> findByStatusCode3(String statusCode) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsurancePort> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsurancePort> findByRemarks(String remarks) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsurancePort> findByStatusCode4(String statusCode) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsurancePort> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsurancePort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ReinsurancePort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ReinsurancePort> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsurancePort> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePort> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findByRemarks2(String remarks) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsurancePort> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePort> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePort> findByRemarks3(String remarks) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsurancePort> findByPortNo5(String portNo) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<ReinsurancePort> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsurancePort> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT PORT_NO, REINSURANCE_REF, STATUS_CODE, RESERVE_AMOUNT, SUM_INSURED FROM QNM.REINSURANCE_PORT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

}
