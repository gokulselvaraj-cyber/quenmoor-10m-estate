/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitTariffRepository - generated from the policy administration domain model; maintained by hand since 2007-01-14.
 */
package com.quenmoor.portal.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates transit tariff for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1998-01-26
 */
@Repository
public class TransitTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitTariff> MAPPER = (rs, row) -> {
        TransitTariff entity = new TransitTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public TransitTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitTariff> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitTariff> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitTariff> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitTariff> findByContactEmail(String contactEmail) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitTariff> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitTariff> findByPriority(int priority) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitTariff> findByCargoClass(String cargoClass) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitTariff> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<TransitTariff> findByCountryCode(String countryCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitTariff> findByQuantity(int quantity) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitTariff> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitTariff> findByContactEmail2(String contactEmail) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitTariff> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitTariff> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitTariff> findByTransitRef(String transitRef) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitTariff> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitTariff> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<TransitTariff> findByBrokerRef(String brokerRef) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<TransitTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<TransitTariff> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<TransitTariff> findByQuantity2(int quantity) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitTariff> findByQuantity3(int quantity) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<TransitTariff> findByTariffNo4(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<TransitTariff> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitTariff> findByCountryCode2(String countryCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitTariff> findByCargoClass2(String cargoClass) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitTariff> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitTariff> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<TransitTariff> findByQuantity4(int quantity) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitTariff> findByTariffNo5(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<TransitTariff> findByCountryCode3(String countryCode) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<TransitTariff> findByTariffNo6(String tariffNo) {
        String sql = "SELECT TARIFF_NO, TRANSIT_REF, APPROVED_FLAG, COUNTRY_CODE, EXPIRY_DATE FROM QNM.TRANSIT_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

}
