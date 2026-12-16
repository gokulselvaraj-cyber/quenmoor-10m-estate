/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLedgerRepository - generated from the policy administration domain model; maintained by hand since 2014-01-02.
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
 * Component that loads hull ledger for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1996-02-15
 */
@Repository
public class HullLedgerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<HullLedger> MAPPER = (rs, row) -> {
        HullLedger entity = new HullLedger();
        entity.setLedgerNo(rs.getString("LEDGER_NO"));
        entity.setHullRef(rs.getString("HULL_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public HullLedgerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<HullLedger> findByLedgerNo(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<HullLedger> findByLedgerNo2(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<HullLedger> findByLineCount(int lineCount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullLedger> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullLedger> findByLineCount2(int lineCount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullLedger> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullLedger> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullLedger> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<HullLedger> findByHullRef(String hullRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullLedger> findByPriority(int priority) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<HullLedger> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullLedger> findByHullRef2(String hullRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullLedger> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullLedger> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullLedger> findByHullRef3(String hullRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullLedger> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullLedger> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullLedger> findByLedgerNo3(String ledgerNo) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LEDGER_NO = ?";
        return jdbc.query(sql, MAPPER, ledgerNo);
    }

    public List<HullLedger> findByRemarks(String remarks) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullLedger> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullLedger> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullLedger> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<HullLedger> findByHullRef4(String hullRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

    public List<HullLedger> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullLedger> findByRemarks2(String remarks) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullLedger> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullLedger> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<HullLedger> findByRemarks3(String remarks) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<HullLedger> findByLineCount3(int lineCount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullLedger> findByLineCount4(int lineCount) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<HullLedger> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<HullLedger> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<HullLedger> findByHullRef5(String hullRef) {
        String sql = "SELECT LEDGER_NO, HULL_REF, REMARKS, SUM_INSURED, PORT_OF_LOADING FROM QNM.HULL_LEDGER WHERE HULL_REF = ?";
        return jdbc.query(sql, MAPPER, hullRef);
    }

}
