/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCurrencyRepository - generated from the policy administration domain model; maintained by hand since 2010-05-21.
 */
package com.quenmoor.claims.reinsurance;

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
 * Component that validates reinsurance currency when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2011-10-10
 */
@Repository
public class ReinsuranceCurrencyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCurrency> MAPPER = (rs, row) -> {
        ReinsuranceCurrency entity = new ReinsuranceCurrency();
        entity.setCurrencyNo(rs.getString("CURRENCY_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        return entity;
    };

    public ReinsuranceCurrencyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCurrency> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCurrency> findByLineCount(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByLineCount2(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findByInsuredName(String insuredName) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo2(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findByLineCount3(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCurrency> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo3(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef6(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByPriority(int priority) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCurrency> findByLineCount4(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo4(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCurrency> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCurrency> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCurrency> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findByLineCount5(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByLineCount6(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByLineCount7(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCurrency> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCurrency> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCurrency> findByInsuredName2(String insuredName) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceCurrency> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findByLineCount8(int lineCount) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<ReinsuranceCurrency> findByPriority2(int priority) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef7(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCurrency> findByInsuredName3(String insuredName) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceCurrency> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCurrency> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCurrency> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef8(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCurrency> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByInsuredName4(String insuredName) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<ReinsuranceCurrency> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceCurrency> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<ReinsuranceCurrency> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef9(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByPriority3(int priority) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<ReinsuranceCurrency> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo5(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCurrency> findByReinsuranceRef10(String reinsuranceRef) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCurrency> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCurrency> findByCurrencyNo6(String currencyNo) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE CURRENCY_NO = ?";
        return jdbc.query(sql, MAPPER, currencyNo);
    }

    public List<ReinsuranceCurrency> findBySettlementDate8(LocalDate settlementDate) {
        String sql = "SELECT CURRENCY_NO, REINSURANCE_REF, TREATY_REF, UPDATED_TS, SETTLEMENT_DATE FROM QNM.REINSURANCE_CURRENCY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
