/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandStatementRepository - generated from the policy administration domain model; maintained by hand since 1994-02-09.
 */
package com.quenmoor.claims.inland;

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
 * Component that validates inland statement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1994-08-20
 */
@Repository
public class InlandStatementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandStatement> MAPPER = (rs, row) -> {
        InlandStatement entity = new InlandStatement();
        entity.setStatementNo(rs.getString("STATEMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public InlandStatementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandStatement> findByInlandRef(String inlandRef) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandStatement> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandStatement> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandStatement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandStatement> findByQuantity(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByQuantity2(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByCargoClass(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandStatement> findByInlandRef2(String inlandRef) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandStatement> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandStatement> findByCountryCode(String countryCode) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandStatement> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandStatement> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandStatement> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandStatement> findByStatementNo(String statementNo) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<InlandStatement> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandStatement> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandStatement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandStatement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandStatement> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandStatement> findByQuantity3(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandStatement> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandStatement> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandStatement> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandStatement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandStatement> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandStatement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandStatement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandStatement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandStatement> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<InlandStatement> findByCountryCode2(String countryCode) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandStatement> findByCountryCode3(String countryCode) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandStatement> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandStatement> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<InlandStatement> findByQuantity4(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByInlandRef3(String inlandRef) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandStatement> findByCountryCode4(String countryCode) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandStatement> findByStatementNo2(String statementNo) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE STATEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, statementNo);
    }

    public List<InlandStatement> findByCargoClass3(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandStatement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandStatement> findByQuantity5(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByQuantity6(int quantity) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<InlandStatement> findByCargoClass4(String cargoClass) {
        String sql = "SELECT STATEMENT_NO, INLAND_REF, UPDATED_TS, CREATED_TS, PORT_OF_DISCHARGE FROM QNM.INLAND_STATEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
