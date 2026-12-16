/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPortRepository - generated from the policy administration domain model; maintained by hand since 2006-05-02.
 */
package com.quenmoor.portal.inland;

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
 * Component that validates inland port ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2022-01-15
 */
@Repository
public class InlandPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandPort> MAPPER = (rs, row) -> {
        InlandPort entity = new InlandPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        return entity;
    };

    public InlandPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandPort> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<InlandPort> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandPort> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandPort> findByPriority(int priority) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPort> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandPort> findByCreatedBy(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPort> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandPort> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByInlandRef(String inlandRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPort> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandPort> findByContainerCount(int containerCount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<InlandPort> findByInlandRef2(String inlandRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPort> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPort> findByContactEmail(String contactEmail) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandPort> findByRemarks(String remarks) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandPort> findByInlandRef3(String inlandRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<InlandPort> findByStatusCode(String statusCode) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPort> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandPort> findByPriority2(int priority) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPort> findByPortNo4(String portNo) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<InlandPort> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPort> findByStatusCode2(String statusCode) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPort> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByContactEmail2(String contactEmail) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandPort> findByPriority3(int priority) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPort> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandPort> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPort> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandPort> findByStatusCode3(String statusCode) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPort> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandPort> findByStatusCode4(String statusCode) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPort> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByContainerCount2(int containerCount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPort> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByInlandRef4(String inlandRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPort> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByCreatedBy5(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandPort> findByContainerCount3(int containerCount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandPort> findByTaxAmount8(BigDecimal taxAmount) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandPort> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByInlandRef5(String inlandRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandPort> findByPortNo5(String portNo) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<InlandPort> findByContactEmail3(String contactEmail) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandPort> findByRemarks2(String remarks) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<InlandPort> findByPriority4(int priority) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandPort> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandPort> findByContactEmail4(String contactEmail) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<InlandPort> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandPort> findByStatusCode5(String statusCode) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandPort> findByCreatedBy6(String createdBy) {
        String sql = "SELECT PORT_NO, INLAND_REF, REMARKS, UPDATED_TS, CONTAINER_COUNT FROM QNM.INLAND_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
