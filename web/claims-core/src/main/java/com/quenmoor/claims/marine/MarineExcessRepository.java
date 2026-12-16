/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExcessRepository - generated from the policy administration domain model; maintained by hand since 2002-07-07.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates marine excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2020-10-21
 */
@Repository
public class MarineExcessRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineExcess> MAPPER = (rs, row) -> {
        MarineExcess entity = new MarineExcess();
        entity.setExcessNo(rs.getString("EXCESS_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public MarineExcessRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineExcess> findByInsuredName(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineExcess> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByPriority(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByCreatedBy(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByExcessNo(String excessNo) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<MarineExcess> findByExcessNo2(String excessNo) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<MarineExcess> findByInsuredName2(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByExcessNo3(String excessNo) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<MarineExcess> findByMarineRef(String marineRef) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExcess> findByVesselName(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineExcess> findByPriority2(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineExcess> findByPriority3(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByLineCount(int lineCount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineExcess> findByInsuredName3(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByInsuredName4(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByLineCount2(int lineCount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineExcess> findByVesselName2(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByInsuredName5(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByLineCount3(int lineCount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineExcess> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByInsuredName6(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByInsuredName7(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineExcess> findByVesselName3(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByCreatedBy2(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByCreatedBy3(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByCreatedBy4(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByInsuredName8(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByVesselName4(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByCreatedBy5(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByPriority4(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineExcess> findByInsuredName9(String insuredName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineExcess> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineExcess> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<MarineExcess> findByLineCount4(int lineCount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineExcess> findByExcessNo4(String excessNo) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE EXCESS_NO = ?";
        return jdbc.query(sql, MAPPER, excessNo);
    }

    public List<MarineExcess> findByVesselName5(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByCreatedBy6(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineExcess> findByCreatedBy7(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByCreatedBy8(String createdBy) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineExcess> findByVesselName6(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByPriority5(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByVesselName7(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByVesselName8(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByPriority6(int priority) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineExcess> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineExcess> findByMarineRef2(String marineRef) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineExcess> findByVesselName9(String vesselName) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineExcess> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineExcess> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXCESS_NO, MARINE_REF, LINE_COUNT, SETTLEMENT_DATE, PORT_OF_DISCHARGE FROM QNM.MARINE_EXCESS WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
