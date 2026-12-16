/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerLineslipRepository - generated from the policy administration domain model; maintained by hand since 2024-11-19.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on broker lineslip for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2015-09-05
 */
@Repository
public class BrokerLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerLineslip> MAPPER = (rs, row) -> {
        BrokerLineslip entity = new BrokerLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public BrokerLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerLineslip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerLineslip> findByQuantity(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByCountryCode(String countryCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLineslip> findByCountryCode2(String countryCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLineslip> findByQuantity2(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerLineslip> findByInsuredName(String insuredName) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerLineslip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerLineslip> findByContainerCount(int containerCount) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerLineslip> findByQuantity3(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerLineslip> findByCreatedBy(String createdBy) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerLineslip> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerLineslip> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<BrokerLineslip> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerLineslip> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerLineslip> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<BrokerLineslip> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<BrokerLineslip> findByContainerCount2(int containerCount) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerLineslip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerLineslip> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerLineslip> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerLineslip> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerLineslip> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByCountryCode3(String countryCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLineslip> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<BrokerLineslip> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerLineslip> findByCountryCode4(String countryCode) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<BrokerLineslip> findByQuantity4(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<BrokerLineslip> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerLineslip> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByQuantity5(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByContainerCount3(int containerCount) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerLineslip> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerLineslip> findByQuantity6(int quantity) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<BrokerLineslip> findByInsuredName2(String insuredName) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<BrokerLineslip> findByContainerCount4(int containerCount) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerLineslip> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerLineslip> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LINESLIP_NO, BROKER_REF, VOYAGE_REF, UPDATED_TS, COUNTRY_CODE FROM QNM.BROKER_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
