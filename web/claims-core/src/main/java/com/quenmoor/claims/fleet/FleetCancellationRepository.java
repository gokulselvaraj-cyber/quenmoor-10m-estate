/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCancellationRepository - generated from the policy administration domain model; maintained by hand since 1995-06-15.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts fleet cancellation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2006-06-07
 */
@Repository
public class FleetCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCancellation> MAPPER = (rs, row) -> {
        FleetCancellation entity = new FleetCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public FleetCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByStatusCode(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByCargoClass(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetCancellation> findByStatusCode2(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByFleetRef(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByStatusCode3(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByStatusCode4(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByFleetRef4(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetCancellation> findByCancellationNo6(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<FleetCancellation> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetCancellation> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByStatusCode5(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetCancellation> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetCancellation> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByStatusCode6(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<FleetCancellation> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByStatusCode7(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByFleetRef5(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<FleetCancellation> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByFleetRef6(String fleetRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCancellation> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCancellation> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCancellation> findByStatusCode8(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<FleetCancellation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<FleetCancellation> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<FleetCancellation> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT CANCELLATION_NO, FLEET_REF, STATUS_CODE, TAX_AMOUNT, BROKER_REF FROM QNM.FLEET_CANCELLATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

}
