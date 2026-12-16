/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCarrierRepository - generated from the policy administration domain model; maintained by hand since 2024-11-01.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reconciles inland carrier for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2025-10-01
 */
@Repository
public class InlandCarrierRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandCarrier> MAPPER = (rs, row) -> {
        InlandCarrier entity = new InlandCarrier();
        entity.setCarrierNo(rs.getString("CARRIER_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public InlandCarrierRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandCarrier> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandCarrier> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCarrier> findByInlandRef(String inlandRef) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandCarrier> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandCarrier> findByStatusCode(String statusCode) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCarrier> findByStatusCode2(String statusCode) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCarrier> findByCarrierNo(String carrierNo) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<InlandCarrier> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandCarrier> findByStatusCode3(String statusCode) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCarrier> findByContactEmail(String contactEmail) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCarrier> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandCarrier> findByStatusCode4(String statusCode) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandCarrier> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandCarrier> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandCarrier> findByCarrierNo2(String carrierNo) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CARRIER_NO = ?";
        return jdbc.query(sql, MAPPER, carrierNo);
    }

    public List<InlandCarrier> findByPriority(int priority) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandCarrier> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandCarrier> findByContainerCount(int containerCount) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandCarrier> findByContainerCount2(int containerCount) {
        String sql = "SELECT CARRIER_NO, INLAND_REF, GROSS_WEIGHT_KG, PRIORITY, VOYAGE_REF FROM QNM.INLAND_CARRIER WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
