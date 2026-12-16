/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCommissionRepository - generated from the policy administration domain model; maintained by hand since 2013-12-25.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates inland commission before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-12-15
 */
@Repository
public class InlandCommissionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCommission> MAPPER = (rs, row) -> {
        InlandCommission entity = new InlandCommission();
        entity.setCommissionNo(rs.getString("COMMISSION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public InlandCommissionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCommission> findByRemarks(String remarks) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCommission> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCommission> findByInlandRef(String inlandRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCommission> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCommission> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandCommission> findByCommissionNo(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandCommission> findByContainerCount(int containerCount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandCommission> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandCommission> findByVoyageRef(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandCommission> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandCommission> findByInlandRef2(String inlandRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCommission> findByInlandRef3(String inlandRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCommission> findByRemarks2(String remarks) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCommission> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandCommission> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandCommission> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandCommission> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandCommission> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandCommission> findByVesselName(String vesselName) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandCommission> findByCommissionNo2(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByVesselName2(String vesselName) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandCommission> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandCommission> findByCommissionNo3(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandCommission> findByCommissionNo4(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByContainerCount2(int containerCount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandCommission> findByCommissionNo5(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByVesselName3(String vesselName) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandCommission> findByContainerCount3(int containerCount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandCommission> findByCommissionNo6(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByPriority(int priority) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCommission> findByCommissionNo7(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandCommission> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandCommission> findByCommissionNo8(String commissionNo) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE COMMISSION_NO = ?";
        return jdbc.query(sql, MAPPER, commissionNo);
    }

    public List<InlandCommission> findByContainerCount4(int containerCount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandCommission> findByRemarks3(String remarks) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCommission> findByRemarks4(String remarks) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandCommission> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandCommission> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandCommission> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandCommission> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandCommission> findByPriority2(int priority) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCommission> findByPriority3(int priority) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCommission> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCommission> findByVesselName4(String vesselName) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandCommission> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandCommission> findByExpiryDate8(LocalDate expiryDate) {
        String sql = "SELECT COMMISSION_NO, INLAND_REF, VOYAGE_REF, EXPIRY_DATE, REMARKS FROM QNM.INLAND_COMMISSION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

}
