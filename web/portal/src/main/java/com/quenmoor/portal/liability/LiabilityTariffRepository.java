/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityTariffRepository - generated from the policy administration domain model; maintained by hand since 2003-04-10.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates liability tariff once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-04-07
 */
@Repository
public class LiabilityTariffRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityTariff> MAPPER = (rs, row) -> {
        LiabilityTariff entity = new LiabilityTariff();
        entity.setTariffNo(rs.getString("TARIFF_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        return entity;
    };

    public LiabilityTariffRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityTariff> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityTariff> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityTariff> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityTariff> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<LiabilityTariff> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityTariff> findByTariffNo(String tariffNo) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<LiabilityTariff> findByBrokerRef(String brokerRef) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityTariff> findByTariffNo2(String tariffNo) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<LiabilityTariff> findByTariffNo3(String tariffNo) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE TARIFF_NO = ?";
        return jdbc.query(sql, MAPPER, tariffNo);
    }

    public List<LiabilityTariff> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityTariff> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityTariff> findByContainerCount(int containerCount) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityTariff> findByContainerCount2(int containerCount) {
        String sql = "SELECT TARIFF_NO, LIABILITY_REF, LIEN_FLAG, PORT_OF_DISCHARGE, CONTAINER_COUNT FROM QNM.LIABILITY_TARIFF WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
