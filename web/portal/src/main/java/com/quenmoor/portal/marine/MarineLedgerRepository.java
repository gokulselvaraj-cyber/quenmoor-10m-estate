/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLedgerRepository - generated from the policy administration domain model; maintained by hand since 2013-04-23.
 */
package com.quenmoor.portal.marine;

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
 * Component that archives marine ledger for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1999-09-12
 */
@Repository
public class MarineLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineLedger> MAPPER = (rs, row) -> {
        MarineLedger entity = new MarineLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public MarineLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineLedger> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLedger> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineLedger> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLedger> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineLedger> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineLedger> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLedger> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineLedger> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLedger> findByPriority(int priority) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineLedger> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineLedger> findByLedgerNo3(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineLedger> findByStatusCode(String statusCode) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineLedger> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineLedger> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineLedger> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLedger> findByLedgerNo4(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineLedger> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineLedger> findByLedgerNo5(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineLedger> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLedger> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLedger> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<MarineLedger> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLedger> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineLedger> findByStatusCode2(String statusCode) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineLedger> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLedger> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<MarineLedger> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineLedger> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineLedger> findByCreatedBy(String createdBy) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineLedger> findByLedgerNo6(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<MarineLedger> findByMarineRef(String marineRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineLedger> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLedger> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LEDGER_NO, MARINE_REF, BROKER_REF, GROSS_WEIGHT_KG, DEDUCTIBLE_AMOUNT FROM QNM.MARINE_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
