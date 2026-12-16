/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2008-12-12.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves transit instalment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-10-10
 */
@Repository
public class TransitInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitInstalment> MAPPER = (rs, row) -> {
        TransitInstalment entity = new TransitInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        return entity;
    };

    public TransitInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitInstalment> findByRemarks(String remarks) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitInstalment> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<TransitInstalment> findByContainerCount(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitInstalment> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitInstalment> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitInstalment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitInstalment> findByPerilCode(String perilCode) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitInstalment> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<TransitInstalment> findByTransitRef(String transitRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInstalment> findByLineCount(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInstalment> findByTransitRef2(String transitRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInstalment> findByVoyageRef(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitInstalment> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitInstalment> findByPriority(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByPerilCode2(String perilCode) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitInstalment> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitInstalment> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<TransitInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<TransitInstalment> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitInstalment> findByPriority2(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByRemarks2(String remarks) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitInstalment> findByRemarks3(String remarks) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<TransitInstalment> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<TransitInstalment> findByQuantity(int quantity) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInstalment> findByPriority3(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByPerilCode3(String perilCode) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<TransitInstalment> findByLineCount2(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInstalment> findByLineCount3(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInstalment> findByQuantity2(int quantity) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInstalment> findByRemarks4(String remarks) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitInstalment> findByQuantity3(int quantity) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitInstalment> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitInstalment> findByPriority4(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByLineCount4(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInstalment> findByPriority5(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByPriority6(int priority) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitInstalment> findByRemarks5(String remarks) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<TransitInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<TransitInstalment> findByLineCount5(int lineCount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<TransitInstalment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitInstalment> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitInstalment> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitInstalment> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<TransitInstalment> findByTransitRef3(String transitRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitInstalment> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitInstalment> findByTransitRef4(String transitRef) {
        String sql = "SELECT INSTALMENT_NO, TRANSIT_REF, QUANTITY, TAX_AMOUNT, REMARKS FROM QNM.TRANSIT_INSTALMENT WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

}
