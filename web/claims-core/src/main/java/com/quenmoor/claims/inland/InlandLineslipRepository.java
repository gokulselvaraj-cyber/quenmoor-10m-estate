/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandLineslipRepository - generated from the policy administration domain model; maintained by hand since 2005-09-14.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves inland lineslip before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-03-23
 */
@Repository
public class InlandLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandLineslip> MAPPER = (rs, row) -> {
        InlandLineslip entity = new InlandLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public InlandLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandLineslip> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByInlandRef(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByPriority(int priority) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLineslip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLineslip> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLineslip> findByPriority2(int priority) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLineslip> findByStatusCode(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByStatusCode2(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByLineCount(int lineCount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandLineslip> findByLineCount2(int lineCount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandLineslip> findByStatusCode3(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByInlandRef2(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLineslip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<InlandLineslip> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLineslip> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByStatusCode4(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByPriority3(int priority) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLineslip> findByStatusCode5(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByLineCount3(int lineCount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandLineslip> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByLineCount4(int lineCount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandLineslip> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLineslip> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByInlandRef3(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLineslip> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<InlandLineslip> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandLineslip> findByPriority4(int priority) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLineslip> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandLineslip> findByInlandRef4(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByPriority5(int priority) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandLineslip> findByStatusCode6(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByStatusCode7(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByLineCount5(int lineCount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandLineslip> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByStatusCode8(String statusCode) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandLineslip> findByInlandRef5(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<InlandLineslip> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandLineslip> findByInlandRef6(String inlandRef) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandLineslip> findByNetAmount11(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, INLAND_REF, APPROVED_FLAG, PRIORITY, BROKER_REF FROM QNM.INLAND_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
