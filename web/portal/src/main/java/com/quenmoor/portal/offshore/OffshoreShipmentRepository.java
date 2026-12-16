/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreShipmentRepository - generated from the policy administration domain model; maintained by hand since 1998-07-15.
 */
package com.quenmoor.portal.offshore;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates offshore shipment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2006-02-01
 */
@Repository
public class OffshoreShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreShipment> MAPPER = (rs, row) -> {
        OffshoreShipment entity = new OffshoreShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setCurrencyCode(rs.getString("CURRENCY_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public OffshoreShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreShipment> findByContactEmail(String contactEmail) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreShipment> findByLineCount(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreShipment> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<OffshoreShipment> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreShipment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreShipment> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreShipment> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<OffshoreShipment> findByCargoClass(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreShipment> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreShipment> findByLineCount2(int lineCount) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<OffshoreShipment> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreShipment> findByShipmentNo2(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<OffshoreShipment> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreShipment> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreShipment> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SHIPMENT_NO, OFFSHORE_REF, UPDATED_TS, REMARKS, CURRENCY_CODE FROM QNM.OFFSHORE_SHIPMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
