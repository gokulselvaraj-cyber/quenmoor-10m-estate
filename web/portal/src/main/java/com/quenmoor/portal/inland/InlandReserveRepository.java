/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReserveRepository - generated from the policy administration domain model; maintained by hand since 2010-05-02.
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
 * Component that reports on inland reserve for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2001-09-06
 */
@Repository
public class InlandReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandReserve> MAPPER = (rs, row) -> {
        InlandReserve entity = new InlandReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public InlandReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<InlandReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<InlandReserve> findByInlandRef(String inlandRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReserve> findByStatusCode(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandReserve> findByPriority(int priority) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandReserve> findByPerilCode(String perilCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandReserve> findByQuantity(int quantity) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandReserve> findByTreatyRef(String treatyRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandReserve> findByStatusCode2(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandReserve> findByPriority2(int priority) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandReserve> findByVesselName(String vesselName) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandReserve> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandReserve> findByInlandRef2(String inlandRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReserve> findByStatusCode3(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandReserve> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandReserve> findByVesselName2(String vesselName) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<InlandReserve> findByInlandRef3(String inlandRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReserve> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReserve> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandReserve> findByInlandRef4(String inlandRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<InlandReserve> findByQuantity2(int quantity) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandReserve> findByInlandRef5(String inlandRef) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandReserve> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandReserve> findByQuantity3(int quantity) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandReserve> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandReserve> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandReserve> findByStatusCode4(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandReserve> findByVesselName3(String vesselName) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<InlandReserve> findByStatusCode5(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandReserve> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReserve> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandReserve> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandReserve> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandReserve> findByStatusCode6(String statusCode) {
        String sql = "SELECT RESERVE_NO, INLAND_REF, UPDATED_TS, QUANTITY, CANCELLED_FLAG FROM QNM.INLAND_RESERVE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
