/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCessionRepository - generated from the policy administration domain model; maintained by hand since 2020-04-16.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates transit cession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2016-09-26
 */
@Repository
public class TransitCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<TransitCession> MAPPER = (rs, row) -> {
        TransitCession entity = new TransitCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setTransitRef(rs.getString("TRANSIT_REF"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        return entity;
    };

    public TransitCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<TransitCession> findByContactEmail(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByCargoClass(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByTransitRef(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByQuantity(int quantity) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByTransitRef2(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByCargoClass2(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByTransitRef3(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByTransitRef4(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByPriority(int priority) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByQuantity2(int quantity) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitCession> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByTransitRef5(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitCession> findByCargoClass3(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByCargoClass4(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByCessionNo7(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByPriority2(int priority) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCession> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByPriority3(int priority) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCession> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByCessionNo8(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByNetAmount5(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByNetAmount6(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByPriority4(int priority) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCession> findByPriority5(int priority) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<TransitCession> findByContactEmail7(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByCargoClass5(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByCessionNo9(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByContactEmail8(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByNetAmount7(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByContactEmail9(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByTransitRef6(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByCessionNo10(String cessionNo) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<TransitCession> findByTransitRef7(String transitRef) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE TRANSIT_REF = ?";
        return jdbc.query(sql, MAPPER, transitRef);
    }

    public List<TransitCession> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitCession> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<TransitCession> findByNetAmount8(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<TransitCession> findByCargoClass6(String cargoClass) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<TransitCession> findByNetAmount9(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<TransitCession> findByQuantity3(int quantity) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitCession> findByNetAmount10(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<TransitCession> findByQuantity4(int quantity) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<TransitCession> findByContactEmail10(String contactEmail) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<TransitCession> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CESSION_NO, TRANSIT_REF, CARGO_CLASS, LIEN_FLAG, CREATED_TS FROM QNM.TRANSIT_CESSION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
