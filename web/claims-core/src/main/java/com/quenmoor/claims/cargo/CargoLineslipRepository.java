/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoLineslipRepository - generated from the policy administration domain model; maintained by hand since 1995-11-02.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens cargo lineslip for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2018-04-22
 */
@Repository
public class CargoLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoLineslip> MAPPER = (rs, row) -> {
        CargoLineslip entity = new CargoLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public CargoLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoLineslip> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoLineslip> findByCargoRef(String cargoRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<CargoLineslip> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoLineslip> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoLineslip> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoLineslip> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoLineslip> findByRemarks(String remarks) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoLineslip> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoLineslip> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<CargoLineslip> findByCreatedBy(String createdBy) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<CargoLineslip> findByCargoRef2(String cargoRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoLineslip> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoLineslip> findByRemarks2(String remarks) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<CargoLineslip> findByQuantity(int quantity) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoLineslip> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoLineslip> findByQuantity2(int quantity) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoLineslip> findByRemarks3(String remarks) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoLineslip> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoLineslip> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<CargoLineslip> findByCargoRef3(String cargoRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoLineslip> findByCreatedBy2(String createdBy) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<CargoLineslip> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoLineslip> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoLineslip> findByCargoRef4(String cargoRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoLineslip> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT LINESLIP_NO, CARGO_REF, NET_AMOUNT, QUANTITY, GROSS_AMOUNT FROM QNM.CARGO_LINESLIP WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

}
