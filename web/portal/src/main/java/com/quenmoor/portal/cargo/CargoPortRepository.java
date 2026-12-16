/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPortRepository - generated from the policy administration domain model; maintained by hand since 1998-08-14.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates cargo port when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-01-03
 */
@Repository
public class CargoPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoPort> MAPPER = (rs, row) -> {
        CargoPort entity = new CargoPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public CargoPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoPort> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findByBrokerRef(String brokerRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoPort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<CargoPort> findByPerilCode(String perilCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoPort> findByCargoRef(String cargoRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoPort> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoPort> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoPort> findByCargoRef2(String cargoRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoPort> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPort> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoPort> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoPort> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoPort> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<CargoPort> findByPerilCode2(String perilCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoPort> findByCargoClass(String cargoClass) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<CargoPort> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoPort> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoPort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoPort> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoPort> findByInsuredName4(String insuredName) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoPort> findByInsuredName5(String insuredName) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<CargoPort> findByCargoClass2(String cargoClass) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<CargoPort> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<CargoPort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<CargoPort> findByCargoClass3(String cargoClass) {
        String sql = "SELECT PORT_NO, CARGO_REF, QUANTITY, PERIL_CODE, GROSS_AMOUNT FROM QNM.CARGO_PORT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
