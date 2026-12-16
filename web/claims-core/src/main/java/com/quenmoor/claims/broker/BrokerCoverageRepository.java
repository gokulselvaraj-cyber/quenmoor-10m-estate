/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCoverageRepository - generated from the policy administration domain model; maintained by hand since 2006-07-01.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on broker coverage once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-08-25
 */
@Repository
public class BrokerCoverageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCoverage> MAPPER = (rs, row) -> {
        BrokerCoverage entity = new BrokerCoverage();
        entity.setCoverageNo(rs.getString("COVERAGE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public BrokerCoverageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCoverage> findByCoverageNo(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<BrokerCoverage> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCoverage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByBrokerRef(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCoverage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCoverage> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCoverage> findByCargoClass(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByCreatedBy(String createdBy) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCoverage> findByCargoClass2(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByCargoClass3(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByCargoClass4(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByQuantity(int quantity) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCoverage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCoverage> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCoverage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByQuantity2(int quantity) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCoverage> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCoverage> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCoverage> findByCoverageNo2(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<BrokerCoverage> findByRemarks(String remarks) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerCoverage> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCoverage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerCoverage> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCoverage> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCoverage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerCoverage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerCoverage> findByRemarks2(String remarks) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<BrokerCoverage> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByCargoClass5(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByCargoClass6(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCoverage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByCreatedBy2(String createdBy) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCoverage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCoverage> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByQuantity3(int quantity) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCoverage> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCoverage> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCoverage> findByCreatedBy3(String createdBy) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCoverage> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByCoverageNo3(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<BrokerCoverage> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<BrokerCoverage> findByPortOfDischarge6(String portOfDischarge) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerCoverage> findByCargoClass7(String cargoClass) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerCoverage> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByQuantity4(int quantity) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCoverage> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerCoverage> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCoverage> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<BrokerCoverage> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerCoverage> findByCoverageNo4(String coverageNo) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE COVERAGE_NO = ?";
        return jdbc.query(sql, MAPPER, coverageNo);
    }

    public List<BrokerCoverage> findByCreatedBy4(String createdBy) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCoverage> findByQuantity5(int quantity) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerCoverage> findByApprovedFlag9(boolean approvedFlag) {
        String sql = "SELECT COVERAGE_NO, BROKER_REF, CREATED_BY, RATE_PCT, EXPIRY_DATE FROM QNM.BROKER_COVERAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
