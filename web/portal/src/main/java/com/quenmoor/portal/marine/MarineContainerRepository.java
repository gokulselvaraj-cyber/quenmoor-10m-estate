/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineContainerRepository - generated from the policy administration domain model; maintained by hand since 2015-12-07.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads marine container before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-08-22
 */
@Repository
public class MarineContainerRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineContainer> MAPPER = (rs, row) -> {
        MarineContainer entity = new MarineContainer();
        entity.setContainerNo(rs.getString("CONTAINER_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public MarineContainerRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineContainer> findByMarineRef(String marineRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineContainer> findByPerilCode(String perilCode) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineContainer> findByMarineRef2(String marineRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineContainer> findByContactEmail(String contactEmail) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineContainer> findByQuantity(int quantity) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineContainer> findByPerilCode2(String perilCode) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineContainer> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineContainer> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineContainer> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineContainer> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineContainer> findByContainerNo(String containerNo) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<MarineContainer> findByMarineRef3(String marineRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineContainer> findByQuantity2(int quantity) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<MarineContainer> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineContainer> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineContainer> findByContainerNo2(String containerNo) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE CONTAINER_NO = ?";
        return jdbc.query(sql, MAPPER, containerNo);
    }

    public List<MarineContainer> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineContainer> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineContainer> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineContainer> findByMarineRef4(String marineRef) {
        String sql = "SELECT CONTAINER_NO, MARINE_REF, VOYAGE_REF, APPROVED_FLAG, PERIL_CODE FROM QNM.MARINE_CONTAINER WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

}
