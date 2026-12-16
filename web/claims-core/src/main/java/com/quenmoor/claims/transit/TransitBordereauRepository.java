/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitBordereauRepository - generated from the policy administration domain model; maintained by hand since 2012-05-18.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on transit bordereau for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-02-26
 */
@Repository
public class TransitBordereauRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitBordereau> MAPPER = (rs, row) -> {
        TransitBordereau entity = new TransitBordereau();
        entity.setBordereauNo(rs.getString("BORDEREAU_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        return entity;
    };

    public TransitBordereauRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitBordereau> findByTransitRef(String transitRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBordereau> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<TransitBordereau> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitBordereau> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<TransitBordereau> findByTransitRef2(String transitRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBordereau> findByTreatyRef(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitBordereau> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<TransitBordereau> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<TransitBordereau> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitBordereau> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<TransitBordereau> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<TransitBordereau> findByBordereauNo(String bordereauNo) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE BORDEREAU_NO = ?";
        return jdbc.query(sql, MAPPER, bordereauNo);
    }

    public List<TransitBordereau> findByTransitRef3(String transitRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBordereau> findByTransitRef4(String transitRef) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitBordereau> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT BORDEREAU_NO, TRANSIT_REF, TREATY_REF, REMARKS, RESERVE_AMOUNT FROM QNM.TRANSIT_BORDEREAU WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
