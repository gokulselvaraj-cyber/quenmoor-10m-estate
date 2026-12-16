/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreSlipRepository - generated from the policy administration domain model; maintained by hand since 1997-08-28.
 */
package com.quenmoor.portal.offshore;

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
 * Component that extracts offshore slip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1994-10-07
 */
@Repository
public class OffshoreSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreSlip> MAPPER = (rs, row) -> {
        OffshoreSlip entity = new OffshoreSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public OffshoreSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreSlip> findByStatusCode(String statusCode) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreSlip> findByPerilCode(String perilCode) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreSlip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreSlip> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreSlip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<OffshoreSlip> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreSlip> findByContainerCount(int containerCount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<OffshoreSlip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreSlip> findByLineCount(int lineCount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreSlip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreSlip> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreSlip> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreSlip> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreSlip> findByPerilCode2(String perilCode) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreSlip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreSlip> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreSlip> findByVesselName(String vesselName) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreSlip> findByStatusCode2(String statusCode) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreSlip> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreSlip> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreSlip> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreSlip> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreSlip> findByStatusCode3(String statusCode) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreSlip> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreSlip> findByLineCount2(int lineCount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreSlip> findByVesselName2(String vesselName) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreSlip> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreSlip> findByVesselName3(String vesselName) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<OffshoreSlip> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreSlip> findByLineCount3(int lineCount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreSlip> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreSlip> findByLineCount4(int lineCount) {
        String sql = "SELECT SLIP_NO, OFFSHORE_REF, SUM_INSURED, LINE_COUNT, SETTLEMENT_DATE FROM QNM.OFFSHORE_SLIP WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
