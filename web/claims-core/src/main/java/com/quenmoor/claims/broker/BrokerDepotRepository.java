/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDepotRepository - generated from the policy administration domain model; maintained by hand since 2005-11-23.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens broker depot ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1997-12-22
 */
@Repository
public class BrokerDepotRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerDepot> MAPPER = (rs, row) -> {
        BrokerDepot entity = new BrokerDepot();
        entity.setDepotNo(rs.getString("DEPOT_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public BrokerDepotRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerDepot> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerDepot> findByRemarks(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByDepotNo(String depotNo) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<BrokerDepot> findByRemarks2(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByBrokerRef(String brokerRef) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDepot> findByRemarks3(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByTreatyRef(String treatyRef) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDepot> findByRemarks4(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerDepot> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerDepot> findByLineCount(int lineCount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerDepot> findByDepotNo2(String depotNo) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<BrokerDepot> findByLineCount2(int lineCount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerDepot> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerDepot> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerDepot> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerDepot> findByRemarks5(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerDepot> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerDepot> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerDepot> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<BrokerDepot> findByDepotNo3(String depotNo) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<BrokerDepot> findByLineCount3(int lineCount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<BrokerDepot> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerDepot> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerDepot> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerDepot> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerDepot> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerDepot> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerDepot> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerDepot> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerDepot> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerDepot> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerDepot> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerDepot> findByDepotNo4(String depotNo) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<BrokerDepot> findByDepotNo5(String depotNo) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE DEPOT_NO = ?";
        return jdbc.query(sql, MAPPER, depotNo);
    }

    public List<BrokerDepot> findByRemarks6(String remarks) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerDepot> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerDepot> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT DEPOT_NO, BROKER_REF, PORT_OF_LOADING, APPROVED_FLAG, LINE_COUNT FROM QNM.BROKER_DEPOT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
