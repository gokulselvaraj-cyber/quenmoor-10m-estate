/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoStatementRepository - generated from the policy administration domain model; maintained by hand since 2012-12-17.
 */
package com.quenmoor.claims.cargo;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches cargo statement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-11-06
 */
@Repository
public class CargoStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoStatement> MAPPER = (rs, row) -> {
        CargoStatement entity = new CargoStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public CargoStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoStatement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoStatement> findByCountryCode(String countryCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoStatement> findByContactEmail(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoStatement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoStatement> findByCountryCode2(String countryCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoStatement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoStatement> findByCargoRef(String cargoRef) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoStatement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoStatement> findByCargoRef2(String cargoRef) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoStatement> findByContactEmail2(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByQuantity(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoStatement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoStatement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoStatement> findByCountryCode3(String countryCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoStatement> findByQuantity2(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoStatement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<CargoStatement> findByContactEmail3(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByQuantity3(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<CargoStatement> findByContactEmail4(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByContactEmail5(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByStatementNo3(String statementNo) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<CargoStatement> findByCountryCode4(String countryCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoStatement> findByContactEmail6(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoStatement> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCargoRef3(String cargoRef) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoStatement> findByCargoRef4(String cargoRef) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoStatement> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoStatement> findByStatementNo4(String statementNo) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<CargoStatement> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCargoRef5(String cargoRef) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoStatement> findByContactEmail7(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoStatement> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<CargoStatement> findByQuantity4(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoStatement> findByContactEmail8(String contactEmail) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoStatement> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCreatedTs10(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<CargoStatement> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoStatement> findByQuantity5(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoStatement> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<CargoStatement> findByQuantity6(int quantity) {
        String sql = "SELECT STATEMENT_NO, CARGO_REF, LIEN_FLAG, COUNTRY_CODE, PORT_OF_DISCHARGE FROM QNM.CARGO_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

}
