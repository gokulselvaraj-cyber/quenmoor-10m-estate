/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePerilRepository - generated from the policy administration domain model; maintained by hand since 2002-10-13.
 */
package com.quenmoor.portal.reinsurance;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reverses reinsurance peril when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2015-05-23
 */
@Repository
public class ReinsurancePerilRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsurancePeril> MAPPER = (rs, row) -> {
        ReinsurancePeril entity = new ReinsurancePeril();
        entity.setPerilNo(rs.getString("PERIL_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public ReinsurancePerilRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsurancePeril> findByPriority(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByPerilNo(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByPriority2(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByVesselName(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByPerilNo2(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByPerilNo3(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePeril> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByPerilNo4(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByPerilNo5(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByPerilNo6(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByPerilNo7(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByPriority3(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByPriority4(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByVesselName2(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByPerilNo8(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByVoyageRef9(String voyageRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsurancePeril> findByPriority5(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsurancePeril> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByPerilNo9(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByPerilNo10(String perilNo) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PERIL_NO = ?";
        return jdbc.query(sql, MAPPER, perilNo);
    }

    public List<ReinsurancePeril> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsurancePeril> findByVesselName3(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByApprovedFlag9(boolean approvedFlag) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsurancePeril> findByVesselName4(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByVesselName5(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByPriority6(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByPriority7(int priority) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsurancePeril> findByReinsuranceRef8(String reinsuranceRef) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsurancePeril> findByVesselName6(String vesselName) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsurancePeril> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<ReinsurancePeril> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PERIL_NO, REINSURANCE_REF, VOYAGE_REF, EXPIRY_DATE, VESSEL_NAME FROM QNM.REINSURANCE_PERIL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
