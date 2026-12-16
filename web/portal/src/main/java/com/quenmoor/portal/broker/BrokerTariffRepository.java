/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerTariffRepository - generated from the policy administration domain model; maintained by hand since 2016-08-04.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches broker tariff once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2013-06-05
 */
@Repository
public class BrokerTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerTariff> MAPPER = (rs, row) -> {
        BrokerTariff entity = new BrokerTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public BrokerTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerTariff> findByCargoClass(String cargoClass) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerTariff> findByContactEmail(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByBrokerRef(String brokerRef) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerTariff> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerTariff> findByContainerCount(int containerCount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerTariff> findByContainerCount2(int containerCount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerTariff> findByContactEmail2(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByContainerCount3(int containerCount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<BrokerTariff> findByPriority(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByQuantity(int quantity) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<BrokerTariff> findByContactEmail3(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<BrokerTariff> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByContactEmail4(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerTariff> findByPriority2(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByPriority3(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerTariff> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerTariff> findByPriority4(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByQuantity2(int quantity) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerTariff> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerTariff> findByTariffNo4(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<BrokerTariff> findByPriority5(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByContactEmail5(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByTariffNo5(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<BrokerTariff> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByPriority6(int priority) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerTariff> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByCargoClass2(String cargoClass) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerTariff> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerTariff> findByQuantity3(int quantity) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerTariff> findByContactEmail6(String contactEmail) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerTariff> findByCargoClass3(String cargoClass) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<BrokerTariff> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerTariff> findByTariffNo6(String tariffNo) {
        String sql = "SELECT TARIFF_NO, BROKER_REF, RESERVE_AMOUNT, QUANTITY, CONTACT_EMAIL FROM QNM.BROKER_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

}
