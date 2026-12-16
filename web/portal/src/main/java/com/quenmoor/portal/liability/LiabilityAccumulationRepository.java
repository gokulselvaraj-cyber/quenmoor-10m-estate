/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2025-10-08.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens liability accumulation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2010-02-15
 */
@Repository
public class LiabilityAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityAccumulation> MAPPER = (rs, row) -> {
        LiabilityAccumulation entity = new LiabilityAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public LiabilityAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityAccumulation> findByVesselName(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityAccumulation> findByCreatedBy(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByPriority(int priority) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityAccumulation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityAccumulation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityAccumulation> findByCargoClass(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAccumulation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAccumulation> findByPriority2(int priority) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByCreatedBy5(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByVesselName2(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityAccumulation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityAccumulation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityAccumulation> findByCreatedBy6(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityAccumulation> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityAccumulation> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityAccumulation> findByPriority3(int priority) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<LiabilityAccumulation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityAccumulation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityAccumulation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityAccumulation> findByAccumulationNo5(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityAccumulation> findByCreatedBy7(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityAccumulation> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAccumulation> findByVesselName3(String vesselName) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<LiabilityAccumulation> findByCreatedBy8(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAccumulation> findByCreatedBy9(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByAccumulationNo6(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<LiabilityAccumulation> findByCreatedBy10(String createdBy) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityAccumulation> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAccumulation> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<LiabilityAccumulation> findByCargoClass4(String cargoClass) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityAccumulation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<LiabilityAccumulation> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAccumulation> findByLineCount3(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityAccumulation> findByPriority4(int priority) {
        String sql = "SELECT ACCUMULATION_NO, LIABILITY_REF, CREATED_BY, APPROVED_FLAG, CANCELLED_FLAG FROM QNM.LIABILITY_ACCUMULATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
