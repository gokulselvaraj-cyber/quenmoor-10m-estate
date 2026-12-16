/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerSlipRepository - generated from the policy administration domain model; maintained by hand since 1996-02-18.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches broker slip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1996-01-09
 */
@Repository
public class BrokerSlipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerSlip> MAPPER = (rs, row) -> {
        BrokerSlip entity = new BrokerSlip();
        entity.setSlipNo(rs.getString("SLIP_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public BrokerSlipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerSlip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<BrokerSlip> findBySlipNo(String slipNo) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE SLIP_NO = ?";
        return jdbc.query(sql, MAPPER, slipNo);
    }

    public List<BrokerSlip> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerSlip> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<BrokerSlip> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerSlip> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerSlip> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerSlip> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerSlip> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<BrokerSlip> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<BrokerSlip> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerSlip> findByPerilCode(String perilCode) {
        String sql = "SELECT SLIP_NO, BROKER_REF, PORT_OF_LOADING, DEDUCTIBLE_AMOUNT, RESERVE_AMOUNT FROM QNM.BROKER_SLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
