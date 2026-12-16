/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAllocationRepository - generated from the policy administration domain model; maintained by hand since 2003-01-27.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads offshore allocation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2012-07-19
 */
@Repository
public class OffshoreAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreAllocation> MAPPER = (rs, row) -> {
        OffshoreAllocation entity = new OffshoreAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public OffshoreAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreAllocation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAllocation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreAllocation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAllocation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAllocation> findByStatusCode(String statusCode) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreAllocation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAllocation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreAllocation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<OffshoreAllocation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAllocation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreAllocation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreAllocation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<OffshoreAllocation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAllocation> findByRemarks(String remarks) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreAllocation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreAllocation> findByRemarks2(String remarks) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreAllocation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<OffshoreAllocation> findByRemarks3(String remarks) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreAllocation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<OffshoreAllocation> findByRemarks4(String remarks) {
        String sql = "SELECT ALLOCATION_NO, OFFSHORE_REF, REMARKS, LIEN_FLAG, BROKER_REF FROM QNM.OFFSHORE_ALLOCATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
