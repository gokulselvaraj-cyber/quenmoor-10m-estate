/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceShipmentRepository - generated from the policy administration domain model; maintained by hand since 1998-01-03.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads reinsurance shipment ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2014-01-20
 */
@Repository
public class ReinsuranceShipmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceShipment> MAPPER = (rs, row) -> {
        ReinsuranceShipment entity = new ReinsuranceShipment();
        entity.setShipmentNo(rs.getString("SHIPMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public ReinsuranceShipmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceShipment> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceShipment> findByPerilCode(String perilCode) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceShipment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceShipment> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<ReinsuranceShipment> findByContactEmail(String contactEmail) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceShipment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceShipment> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceShipment> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceShipment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<ReinsuranceShipment> findByPerilCode2(String perilCode) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<ReinsuranceShipment> findByContactEmail3(String contactEmail) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceShipment> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceShipment> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceShipment> findByShipmentNo(String shipmentNo) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE SHIPMENT_NO = ?";
        return jdbc.query(sql, MAPPER, shipmentNo);
    }

    public List<ReinsuranceShipment> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT SHIPMENT_NO, REINSURANCE_REF, CREATED_TS, NET_AMOUNT, EFFECTIVE_DATE FROM QNM.REINSURANCE_SHIPMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

}
