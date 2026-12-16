/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceContainerRepository - generated from the policy administration domain model; maintained by hand since 1999-04-09.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that approves reinsurance container for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1994-09-17
 */
@Repository
public class ReinsuranceContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceContainer> MAPPER = (rs, row) -> {
        ReinsuranceContainer entity = new ReinsuranceContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public ReinsuranceContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceContainer> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findByPerilCode(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByCreatedBy(String createdBy) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceContainer> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceContainer> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceContainer> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceContainer> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByCargoClass(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceContainer> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceContainer> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceContainer> findByPerilCode3(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByPerilCode4(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByPerilCode5(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceContainer> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceContainer> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<ReinsuranceContainer> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceContainer> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceContainer> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceContainer> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceContainer> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceContainer> findByPerilCode6(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByPerilCode7(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceContainer> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceContainer> findBySettlementDate9(LocalDate settlementDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceContainer> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceContainer> findByPerilCode8(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceContainer> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<ReinsuranceContainer> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceContainer> findByPerilCode9(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceContainer> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<ReinsuranceContainer> findByPerilCode10(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceContainer> findByPerilCode11(String perilCode) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceContainer> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<ReinsuranceContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<ReinsuranceContainer> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<ReinsuranceContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, REINSURANCE_REF, EFFECTIVE_DATE, GROSS_AMOUNT, CREATED_TS FROM QNM.REINSURANCE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

}
