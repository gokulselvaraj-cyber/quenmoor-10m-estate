/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSalvageRepository - generated from the policy administration domain model; maintained by hand since 2025-04-12.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance salvage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2011-01-01
 */
@Repository
public class ReinsuranceSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceSalvage> MAPPER = (rs, row) -> {
        ReinsuranceSalvage entity = new ReinsuranceSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        return entity;
    };

    public ReinsuranceSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceSalvage> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSalvage> findByCountryCode(String countryCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceSalvage> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ReinsuranceSalvage> findByCountryCode2(String countryCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceSalvage> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSalvage> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSalvage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findByPerilCode(String perilCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSalvage> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSalvage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findByRemarks(String remarks) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceSalvage> findByPerilCode2(String perilCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ReinsuranceSalvage> findByRemarks2(String remarks) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceSalvage> findByVesselName(String vesselName) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSalvage> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceSalvage> findByCreatedBy(String createdBy) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceSalvage> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceSalvage> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSalvage> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSalvage> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceSalvage> findByRemarks3(String remarks) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceSalvage> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<ReinsuranceSalvage> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSalvage> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceSalvage> findByCountryCode3(String countryCode) {
        String sql = "SELECT SALVAGE_NO, REINSURANCE_REF, NET_AMOUNT, PERIL_CODE, RESERVE_AMOUNT FROM QNM.REINSURANCE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

}
