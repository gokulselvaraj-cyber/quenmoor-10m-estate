/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSlipRepository - generated from the policy administration domain model; maintained by hand since 2024-09-03.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles reinsurance slip for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2008-10-24
 */
@Repository
public class ReinsuranceSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceSlip> MAPPER = (rs, row) -> {
        ReinsuranceSlip entity = new ReinsuranceSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public ReinsuranceSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceSlip> findByPerilCode(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSlip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByContainerCount(int containerCount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceSlip> findByVesselName(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSlip> findByVesselName2(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByVesselName3(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByVesselName4(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSlip> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceSlip> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByCargoClass(String cargoClass) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByPerilCode2(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByPerilCode3(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByPerilCode4(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef8(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByContainerCount2(int containerCount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceSlip> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSlip> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSlip> findBySlipNo5(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByPerilCode5(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByContactEmail(String contactEmail) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSlip> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByVesselName5(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSlip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceSlip> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByPerilCode6(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findBySlipNo6(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByVesselName6(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByContainerCount3(int containerCount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceSlip> findByPerilCode7(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSlip> findByReinsuranceRef9(String reinsuranceRef) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceSlip> findByPerilCode8(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByPerilCode9(String perilCode) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceSlip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceSlip> findBySlipNo7(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<ReinsuranceSlip> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceSlip> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceSlip> findByVesselName7(String vesselName) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<ReinsuranceSlip> findByContactEmail4(String contactEmail) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceSlip> findByContainerCount4(int containerCount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceSlip> findByContainerCount5(int containerCount) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceSlip> findBySlipNo8(String slipNo) {
        String sql = "SELECT SLIP_NO, REINSURANCE_REF, GROSS_AMOUNT, PERIL_CODE, CARGO_CLASS FROM QNM.REINSURANCE_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

}
