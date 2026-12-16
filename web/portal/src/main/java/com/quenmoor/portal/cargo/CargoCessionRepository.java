/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCessionRepository - generated from the policy administration domain model; maintained by hand since 2013-08-27.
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
 * Component that screens cargo cession once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-11-13
 */
@Repository
public class CargoCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<CargoCession> MAPPER = (rs, row) -> {
        CargoCession entity = new CargoCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setCargoRef(rs.getString("CARGO_REF"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        return entity;
    };

    public CargoCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<CargoCession> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoCession> findByRemarks(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCession> findByRemarks2(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByRemarks3(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByCargoRef(String cargoRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCession> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByPriority(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCession> findByCountryCode(String countryCode) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCession> findByCountryCode2(String countryCode) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCession> findByPriority2(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByRemarks4(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCession> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByPriority3(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByPriority4(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCession> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCession> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<CargoCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByRemarks5(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByRemarks6(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByTreatyRef(String treatyRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoCession> findByPriority5(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByEffectiveDate6(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<CargoCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByRemarks7(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByPriority6(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByEffectiveDate7(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoCession> findByRemarks8(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByDeductibleAmount9(BigDecimal deductibleAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<CargoCession> findByCargoRef2(String cargoRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCession> findByCargoRef3(String cargoRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCession> findByEffectiveDate8(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByQuantity(int quantity) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCession> findByEffectiveDate9(LocalDate effectiveDate) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<CargoCession> findByPriority7(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByPriority8(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByQuantity2(int quantity) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<CargoCession> findByCessionNo7(String cessionNo) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<CargoCession> findByCargoRef4(String cargoRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCession> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<CargoCession> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<CargoCession> findByPriority9(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<CargoCession> findByCargoRef5(String cargoRef) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE CARGO_REF = ?";
        return jdbc.query(sql, MAPPER, cargoRef);
    }

    public List<CargoCession> findByCountryCode3(String countryCode) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<CargoCession> findByRemarks9(String remarks) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<CargoCession> findByPriority10(int priority) {
        String sql = "SELECT CESSION_NO, CARGO_REF, PRIORITY, COUNTRY_CODE, TREATY_REF FROM QNM.CARGO_CESSION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

}
