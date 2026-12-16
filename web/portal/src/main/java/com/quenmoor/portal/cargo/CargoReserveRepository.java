/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoReserveRepository - generated from the policy administration domain model; maintained by hand since 2001-11-09.
 */
package com.quenmoor.portal.cargo;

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
 * Component that archives cargo reserve after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2019-02-10
 */
@Repository
public class CargoReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoReserve> MAPPER = (rs, row) -> {
        CargoReserve entity = new CargoReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public CargoReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoReserve> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoReserve> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoReserve> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoReserve> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoReserve> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoReserve> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReserve> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoReserve> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoReserve> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoReserve> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoReserve> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoReserve> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<CargoReserve> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoReserve> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<CargoReserve> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoReserve> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoReserve> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReserve> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoReserve> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoReserve> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoReserve> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<CargoReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<CargoReserve> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoReserve> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoReserve> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, CARGO_REF, APPROVED_FLAG, DEDUCTIBLE_AMOUNT, BROKER_REF FROM QNM.CARGO_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
