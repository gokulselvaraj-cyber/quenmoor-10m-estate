/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRouteRepository - generated from the policy administration domain model; maintained by hand since 1996-10-16.
 */
package com.quenmoor.claims.storage;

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
 * Component that recalculates storage route for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2010-09-13
 */
@Repository
public class StorageRouteRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageRoute> MAPPER = (rs, row) -> {
        StorageRoute entity = new StorageRoute();
        entity.setRouteNo(rs.getString("ROUTE_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public StorageRouteRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageRoute> findByRouteNo(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByStorageRef(String storageRef) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRoute> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRoute> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageRoute> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageRoute> findByRemarks(String remarks) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageRoute> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageRoute> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageRoute> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageRoute> findByStorageRef2(String storageRef) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRoute> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageRoute> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageRoute> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRoute> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByCargoClass(String cargoClass) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRoute> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageRoute> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<StorageRoute> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRoute> findByCountryCode(String countryCode) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<StorageRoute> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByRouteNo2(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageRoute> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRoute> findByRemarks2(String remarks) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageRoute> findByStorageRef3(String storageRef) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE STORAGE_REF = ?";
        return jdbc.query(sql, MAPPER, storageRef);
    }

    public List<StorageRoute> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByCargoClass3(String cargoClass) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<StorageRoute> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRoute> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageRoute> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<StorageRoute> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<StorageRoute> findByRouteNo3(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findByRouteNo4(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageRoute> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<StorageRoute> findByRemarks3(String remarks) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageRoute> findByRouteNo5(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageRoute> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<StorageRoute> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageRoute> findByRouteNo6(String routeNo) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE ROUTE_NO = ?";
        return jdbc.query(sql, MAPPER, routeNo);
    }

    public List<StorageRoute> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<StorageRoute> findByRemarks4(String remarks) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<StorageRoute> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT ROUTE_NO, STORAGE_REF, GROSS_AMOUNT, PORT_OF_DISCHARGE, RESERVE_AMOUNT FROM QNM.STORAGE_ROUTE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

}
