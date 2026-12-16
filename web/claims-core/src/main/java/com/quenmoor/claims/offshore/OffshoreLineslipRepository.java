/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreLineslipRepository - generated from the policy administration domain model; maintained by hand since 2000-06-06.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles offshore lineslip for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2021-05-05
 */
@Repository
public class OffshoreLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreLineslip> MAPPER = (rs, row) -> {
        OffshoreLineslip entity = new OffshoreLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public OffshoreLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreLineslip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<OffshoreLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<OffshoreLineslip> findByContainerCount(int containerCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLineslip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreLineslip> findByRemarks(String remarks) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreLineslip> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreLineslip> findByContainerCount2(int containerCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLineslip> findByContainerCount3(int containerCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLineslip> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLineslip> findByContainerCount4(int containerCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreLineslip> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreLineslip> findByPerilCode(String perilCode) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreLineslip> findByPerilCode2(String perilCode) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreLineslip> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreLineslip> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<OffshoreLineslip> findByRemarks2(String remarks) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreLineslip> findByLineCount(int lineCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<OffshoreLineslip> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreLineslip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreLineslip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreLineslip> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreLineslip> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreLineslip> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreLineslip> findByLineCount2(int lineCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreLineslip> findByRemarks3(String remarks) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreLineslip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreLineslip> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreLineslip> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreLineslip> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreLineslip> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreLineslip> findByLineCount3(int lineCount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreLineslip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreLineslip> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, OFFSHORE_REF, PERIL_CODE, TREATY_REF, BROKER_REF FROM QNM.OFFSHORE_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
