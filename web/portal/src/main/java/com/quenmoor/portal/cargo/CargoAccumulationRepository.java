/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoAccumulationRepository - generated from the policy administration domain model; maintained by hand since 2009-09-07.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates cargo accumulation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-06-16
 */
@Repository
public class CargoAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoAccumulation> MAPPER = (rs, row) -> {
        CargoAccumulation entity = new CargoAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        return entity;
    };

    public CargoAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoAccumulation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoAccumulation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoAccumulation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoAccumulation> findByQuantity(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoAccumulation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoAccumulation> findByQuantity2(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByCargoRef(String cargoRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAccumulation> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoAccumulation> findByCargoRef2(String cargoRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAccumulation> findByQuantity3(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByCargoRef3(String cargoRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAccumulation> findByQuantity4(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByLineCount(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoAccumulation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoAccumulation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoAccumulation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<CargoAccumulation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<CargoAccumulation> findByLineCount2(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByQuantity5(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<CargoAccumulation> findByQuantity6(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByContactEmail(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAccumulation> findByLineCount3(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByPerilCode(String perilCode) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoAccumulation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoAccumulation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoAccumulation> findByQuantity7(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<CargoAccumulation> findByPerilCode2(String perilCode) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoAccumulation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoAccumulation> findByCargoRef4(String cargoRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAccumulation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoAccumulation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoAccumulation> findByQuantity8(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<CargoAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<CargoAccumulation> findByLineCount4(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<CargoAccumulation> findByPerilCode3(String perilCode) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<CargoAccumulation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoAccumulation> findByLineCount5(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAccumulation> findByAccumulationNo5(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<CargoAccumulation> findByQuantity9(int quantity) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoAccumulation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoAccumulation> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoAccumulation> findByCargoRef5(String cargoRef) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoAccumulation> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<CargoAccumulation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoAccumulation> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<CargoAccumulation> findByLineCount6(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<CargoAccumulation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<CargoAccumulation> findByLineCount7(int lineCount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<CargoAccumulation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ACCUMULATION_NO, CARGO_REF, SUM_INSURED, DEDUCTIBLE_AMOUNT, PORT_OF_LOADING FROM QNM.CARGO_ACCUMULATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

}
