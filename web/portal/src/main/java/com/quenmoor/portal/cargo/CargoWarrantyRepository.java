/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoWarrantyRepository - generated from the policy administration domain model; maintained by hand since 2020-11-02.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts cargo warranty for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2011-12-28
 */
@Repository
public class CargoWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoWarranty> MAPPER = (rs, row) -> {
        CargoWarranty entity = new CargoWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        return entity;
    };

    public CargoWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoWarranty> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoWarranty> findByCargoRef(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByContactEmail(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<CargoWarranty> findByQuantity(int quantity) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoWarranty> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByCargoRef2(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByContactEmail2(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByCargoRef3(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoWarranty> findByContactEmail3(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoWarranty> findByLineCount(int lineCount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoWarranty> findByQuantity2(int quantity) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoWarranty> findByCargoRef4(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByCountryCode(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByCargoRef5(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByCountryCode2(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByCargoRef6(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByLineCount2(int lineCount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoWarranty> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoWarranty> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoWarranty> findByCountryCode3(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByContactEmail4(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByLineCount3(int lineCount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoWarranty> findByCargoRef7(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByCountryCode4(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByLineCount4(int lineCount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoWarranty> findByContactEmail5(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByQuantity3(int quantity) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoWarranty> findByCargoRef8(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByCountryCode5(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByLineCount5(int lineCount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoWarranty> findByContactEmail6(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByContactEmail7(String contactEmail) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<CargoWarranty> findByWarrantyNo3(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<CargoWarranty> findByGrossAmount9(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByQuantity4(int quantity) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoWarranty> findByCountryCode6(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByCargoRef9(String cargoRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoWarranty> findByGrossAmount10(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByCountryCode7(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByCountryCode8(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoWarranty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<CargoWarranty> findByCountryCode9(String countryCode) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoWarranty> findByGrossAmount11(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoWarranty> findByQuantity5(int quantity) {
        String sql = "SELECT WARRANTY_NO, CARGO_REF, GROSS_AMOUNT, QUANTITY, LINE_COUNT FROM QNM.CARGO_WARRANTY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
