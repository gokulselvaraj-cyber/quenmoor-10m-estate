/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitLedgerRepository - generated from the policy administration domain model; maintained by hand since 2012-09-04.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens transit ledger when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2005-12-10
 */
@Repository
public class TransitLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitLedger> MAPPER = (rs, row) -> {
        TransitLedger entity = new TransitLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public TransitLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitLedger> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitLedger> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByCreatedBy(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByRemarks(String remarks) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitLedger> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByPriority(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<TransitLedger> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByCreatedBy3(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitLedger> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByPriority2(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByPriority3(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitLedger> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitLedger> findByCreatedBy4(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByPriority4(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<TransitLedger> findByTransitRef(String transitRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLedger> findByCreatedBy5(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByContainerCount(int containerCount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitLedger> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByPriority5(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findByLedgerNo3(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<TransitLedger> findByCreatedBy6(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByCreatedBy7(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByRemarks2(String remarks) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitLedger> findByPriority6(int priority) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitLedger> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByRemarks3(String remarks) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitLedger> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByRemarks4(String remarks) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitLedger> findByCreatedBy8(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByCreatedBy9(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByTransitRef2(String transitRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLedger> findByLedgerNo4(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<TransitLedger> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByContainerCount2(int containerCount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitLedger> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<TransitLedger> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitLedger> findByContainerCount3(int containerCount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitLedger> findByTransitRef3(String transitRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitLedger> findByCreatedBy10(String createdBy) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<TransitLedger> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitLedger> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitLedger> findByRemarks5(String remarks) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitLedger> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitLedger> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT LEDGER_NO, TRANSIT_REF, BROKER_REF, REMARKS, PORT_OF_DISCHARGE FROM QNM.TRANSIT_LEDGER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
