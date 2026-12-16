/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSlipRepository - generated from the policy administration domain model; maintained by hand since 2020-01-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates transit slip for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2020-03-11
 */
@Repository
public class TransitSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitSlip> MAPPER = (rs, row) -> {
        TransitSlip entity = new TransitSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public TransitSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitSlip> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitSlip> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitSlip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitSlip> findByCargoClass(String cargoClass) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitSlip> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSlip> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitSlip> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitSlip> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSlip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitSlip> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByRemarks(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByTransitRef(String transitRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSlip> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findByTransitRef2(String transitRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSlip> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitSlip> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByRemarks2(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitSlip> findByRemarks3(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSlip> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findByTransitRef3(String transitRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSlip> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitSlip> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitSlip> findByTransitRef4(String transitRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSlip> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitSlip> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSlip> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByRemarks4(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findBySlipNo2(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<TransitSlip> findByRemarks5(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findBySlipNo3(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findByTransitRef5(String transitRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitSlip> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findBySumInsured7(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findBySlipNo4(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findBySlipNo5(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findBySumInsured8(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByRemarks6(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<TransitSlip> findByRemarks7(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByCargoClass4(String cargoClass) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitSlip> findByVoyageRef9(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<TransitSlip> findBySlipNo6(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findBySlipNo7(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findByRemarks8(String remarks) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitSlip> findByVoyageRef10(String voyageRef) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitSlip> findBySlipNo8(String slipNo) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<TransitSlip> findBySumInsured9(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findBySumInsured10(BigDecimal sumInsured) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<TransitSlip> findByCargoClass5(String cargoClass) {
        String sql = "SELECT SLIP_NO, TRANSIT_REF, EFFECTIVE_DATE, SETTLEMENT_DATE, EXPIRY_DATE FROM QNM.TRANSIT_SLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
