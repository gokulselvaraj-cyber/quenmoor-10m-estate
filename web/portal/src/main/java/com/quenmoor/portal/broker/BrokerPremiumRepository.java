/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPremiumRepository - generated from the policy administration domain model; maintained by hand since 2011-05-06.
 */
package com.quenmoor.portal.broker;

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
 * Component that allocates broker premium for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2000-10-20
 */
@Repository
public class BrokerPremiumRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerPremium> MAPPER = (rs, row) -> {
        BrokerPremium entity = new BrokerPremium();
        entity.setPremiumNo(rs.getString("PREMIUM_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public BrokerPremiumRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerPremium> findByCargoClass(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPremium> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPremium> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPremium> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPremium> findByPerilCode(String perilCode) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPremium> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPremium> findByInsuredName(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findByInsuredName2(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPremium> findByInsuredName3(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPremium> findByPerilCode2(String perilCode) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPremium> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPremium> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByCreatedBy(String createdBy) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPremium> findByPremiumNo(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<BrokerPremium> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPremium> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByCargoClass4(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPremium> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPremium> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPremium> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPremium> findByPremiumNo2(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<BrokerPremium> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findByInsuredName4(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByPriority(int priority) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerPremium> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerPremium> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByPerilCode3(String perilCode) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<BrokerPremium> findByPriority2(int priority) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerPremium> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerPremium> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPremium> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerPremium> findByPremiumNo3(String premiumNo) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE PREMIUM_NO = ?";
        return jdbc.query(sql, MAPPER, premiumNo);
    }

    public List<BrokerPremium> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<BrokerPremium> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findByInsuredName5(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerPremium> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<BrokerPremium> findByCargoClass5(String cargoClass) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerPremium> findByInsuredName6(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerPremium> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerPremium> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<BrokerPremium> findByInsuredName7(String insuredName) {
        String sql = "SELECT PREMIUM_NO, BROKER_REF, PERIL_CODE, CREATED_BY, PRIORITY FROM QNM.BROKER_PREMIUM WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

}
