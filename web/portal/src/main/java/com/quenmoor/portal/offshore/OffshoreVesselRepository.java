/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreVesselRepository - generated from the policy administration domain model; maintained by hand since 2021-10-11.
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
 * Component that recalculates offshore vessel for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2007-12-08
 */
@Repository
public class OffshoreVesselRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreVessel> MAPPER = (rs, row) -> {
        OffshoreVessel entity = new OffshoreVessel();
        entity.setVesselNo(rs.getString("VESSEL_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public OffshoreVesselRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreVessel> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreVessel> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreVessel> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreVessel> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreVessel> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreVessel> findByVesselNo(String vesselNo) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<OffshoreVessel> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreVessel> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreVessel> findByPerilCode(String perilCode) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreVessel> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreVessel> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreVessel> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreVessel> findByVesselNo2(String vesselNo) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<OffshoreVessel> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreVessel> findByPerilCode2(String perilCode) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreVessel> findByCreatedBy(String createdBy) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreVessel> findByVesselNo3(String vesselNo) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE VESSEL_NO = ?";
        return jdbc.query(sql, MAPPER, vesselNo);
    }

    public List<OffshoreVessel> findByPerilCode3(String perilCode) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreVessel> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreVessel> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreVessel> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreVessel> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreVessel> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreVessel> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreVessel> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreVessel> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT VESSEL_NO, OFFSHORE_REF, CREATED_BY, APPROVED_FLAG, SETTLEMENT_DATE FROM QNM.OFFSHORE_VESSEL WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
