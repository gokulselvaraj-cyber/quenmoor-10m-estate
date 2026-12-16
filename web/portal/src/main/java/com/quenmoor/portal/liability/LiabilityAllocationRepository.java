/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAllocationRepository - generated from the policy administration domain model; maintained by hand since 2025-08-20.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates liability allocation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2008-08-23
 */
@Repository
public class LiabilityAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityAllocation> MAPPER = (rs, row) -> {
        LiabilityAllocation entity = new LiabilityAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public LiabilityAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<LiabilityAllocation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAllocation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByQuantity(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAllocation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByQuantity2(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAllocation> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAllocation> findByContainerCount(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityAllocation> findByQuantity3(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityAllocation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<LiabilityAllocation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityAllocation> findByQuantity4(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityAllocation> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAllocation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<LiabilityAllocation> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAllocation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityAllocation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByQuantity5(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityAllocation> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByContainerCount3(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityAllocation> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityAllocation> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<LiabilityAllocation> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<LiabilityAllocation> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityAllocation> findByQuantity6(int quantity) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityAllocation> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<LiabilityAllocation> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<LiabilityAllocation> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, LIABILITY_REF, UPDATED_TS, BROKER_REF, QUANTITY FROM QNM.LIABILITY_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
