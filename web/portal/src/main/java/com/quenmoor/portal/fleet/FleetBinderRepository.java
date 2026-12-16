/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetBinderRepository - generated from the policy administration domain model; maintained by hand since 2018-08-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads fleet binder after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2012-01-11
 */
@Repository
public class FleetBinderRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetBinder> MAPPER = (rs, row) -> {
        FleetBinder entity = new FleetBinder();
        entity.setBinderNo(rs.getString("BINDER_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public FleetBinderRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetBinder> findByBinderNo(String binderNo) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BINDER_NO = ?";
        return jdbc.query(sql, MAPPER, binderNo);
    }

    public List<FleetBinder> findByQuantity(int quantity) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetBinder> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetBinder> findByLineCount(int lineCount) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<FleetBinder> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetBinder> findByVoyageRef(String voyageRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetBinder> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetBinder> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<FleetBinder> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<FleetBinder> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<FleetBinder> findByBrokerRef(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetBinder> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetBinder> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetBinder> findByQuantity2(int quantity) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetBinder> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetBinder> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetBinder> findByQuantity3(int quantity) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetBinder> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetBinder> findByQuantity4(int quantity) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetBinder> findByQuantity5(int quantity) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<FleetBinder> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT BINDER_NO, FLEET_REF, QUANTITY, SETTLEMENT_DATE, SUM_INSURED FROM QNM.FLEET_BINDER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

}
