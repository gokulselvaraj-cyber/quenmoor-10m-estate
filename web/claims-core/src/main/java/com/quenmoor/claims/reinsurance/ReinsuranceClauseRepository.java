/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceClauseRepository - generated from the policy administration domain model; maintained by hand since 2024-12-08.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts reinsurance clause for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2023-11-25
 */
@Repository
public class ReinsuranceClauseRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceClause> MAPPER = (rs, row) -> {
        ReinsuranceClause entity = new ReinsuranceClause();
        entity.setClauseNo(rs.getString("CLAUSE_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ReinsuranceClauseRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceClause> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClause> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClause> findByClauseNo(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceClause> findByClauseNo2(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findByPriority(int priority) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceClause> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByClauseNo3(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClause> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClause> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClause> findByRemarks(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByRemarks2(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClause> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByRemarks3(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPriority2(int priority) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceClause> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceClause> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByRemarks4(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByRemarks5(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPortOfDischarge7(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceClause> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClause> findByPortOfDischarge8(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByPortOfDischarge9(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByClauseNo4(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClause> findByPriority3(int priority) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceClause> findByRemarks6(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByRemarks7(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPortOfDischarge10(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceClause> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceClause> findByClauseNo5(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceClause> findByPriority4(int priority) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceClause> findByClauseNo6(String clauseNo) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE CLAUSE_NO = ?";
        return jdbc.query(sql, MAPPER, clauseNo);
    }

    public List<ReinsuranceClause> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceClause> findByPortOfDischarge11(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClause> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<ReinsuranceClause> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceClause> findByPriority5(int priority) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceClause> findByRemarks8(String remarks) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceClause> findByPortOfDischarge12(String portOfDischarge) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceClause> findByBrokerRef9(String brokerRef) {
        String sql = "SELECT CLAUSE_NO, REINSURANCE_REF, SETTLEMENT_DATE, REMARKS, BROKER_REF FROM QNM.REINSURANCE_CLAUSE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
