/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityWarrantyRepository - generated from the policy administration domain model; maintained by hand since 2004-02-10.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens liability warranty for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1997-09-05
 */
@Repository
public class LiabilityWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityWarranty> MAPPER = (rs, row) -> {
        LiabilityWarranty entity = new LiabilityWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public LiabilityWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityWarranty> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityWarranty> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<LiabilityWarranty> findByStatusCode(String statusCode) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<LiabilityWarranty> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<LiabilityWarranty> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityWarranty> findByCreatedBy(String createdBy) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityWarranty> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityWarranty> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<LiabilityWarranty> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<LiabilityWarranty> findByStatusCode2(String statusCode) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityWarranty> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<LiabilityWarranty> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityWarranty> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, LIABILITY_REF, CREATED_BY, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.LIABILITY_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
