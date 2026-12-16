/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreLedgerRepository - generated from the policy administration domain model; maintained by hand since 2010-05-13.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches offshore ledger for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2016-08-03
 */
@Repository
public class OffshoreLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreLedger> MAPPER = (rs, row) -> {
        OffshoreLedger entity = new OffshoreLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public OffshoreLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreLedger> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreLedger> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreLedger> findByCargoClass(String cargoClass) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreLedger> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreLedger> findByInsuredName(String insuredName) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreLedger> findByContainerCount(int containerCount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLedger> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreLedger> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreLedger> findByContainerCount2(int containerCount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLedger> findByInsuredName2(String insuredName) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreLedger> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreLedger> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLedger> findByInsuredName3(String insuredName) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreLedger> findByContainerCount3(int containerCount) {
        String sql = "SELECT LEDGER_NO, OFFSHORE_REF, LIEN_FLAG, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.OFFSHORE_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
