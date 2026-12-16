/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPolicyRepository - generated from the policy administration domain model; maintained by hand since 1998-10-05.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches cargo policy for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2005-06-15
 */
@Repository
public class CargoPolicyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoPolicy> MAPPER = (rs, row) -> {
        CargoPolicy entity = new CargoPolicy();
        entity.setPolicyNo(rs.getString("POLICY_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public CargoPolicyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoPolicy> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoPolicy> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoPolicy> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPolicy> findByCargoRef(String cargoRef) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPolicy> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoPolicy> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoPolicy> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoPolicy> findByPolicyNo(String policyNo) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<CargoPolicy> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoPolicy> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoPolicy> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoPolicy> findByPolicyNo2(String policyNo) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE POLICY_NO = ?";
        return jdbc.query(sql, MAPPER, policyNo);
    }

    public List<CargoPolicy> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoPolicy> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoPolicy> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<CargoPolicy> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT POLICY_NO, CARGO_REF, CREATED_TS, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.CARGO_POLICY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
