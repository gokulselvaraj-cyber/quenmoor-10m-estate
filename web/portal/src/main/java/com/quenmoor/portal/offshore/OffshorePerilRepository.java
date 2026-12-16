/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePerilRepository - generated from the policy administration domain model; maintained by hand since 2019-06-04.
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
 * Component that reconciles offshore peril after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2023-01-18
 */
@Repository
public class OffshorePerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshorePeril> MAPPER = (rs, row) -> {
        OffshorePeril entity = new OffshorePeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public OffshorePerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshorePeril> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshorePeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<OffshorePeril> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePeril> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePeril> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePeril> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshorePeril> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshorePeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<OffshorePeril> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshorePeril> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshorePeril> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePeril> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshorePeril> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePeril> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePeril> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePeril> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshorePeril> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshorePeril> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshorePeril> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<OffshorePeril> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshorePeril> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshorePeril> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshorePeril> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, OFFSHORE_REF, SURVEYOR_REF, CONTAINER_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
