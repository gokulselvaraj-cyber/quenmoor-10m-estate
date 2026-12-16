/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandWarrantyRepository - generated from the policy administration domain model; maintained by hand since 1996-11-21.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches inland warranty once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-06-17
 */
@Repository
public class InlandWarrantyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandWarranty> MAPPER = (rs, row) -> {
        InlandWarranty entity = new InlandWarranty();
        entity.setWarrantyNo(rs.getString("WARRANTY_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public InlandWarrantyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandWarranty> findByLineCount(int lineCount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandWarranty> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandWarranty> findByCargoClass(String cargoClass) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandWarranty> findByPerilCode(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByCountryCode(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandWarranty> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandWarranty> findByCountryCode2(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByCountryCode3(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandWarranty> findByPriority(int priority) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandWarranty> findByCargoClass2(String cargoClass) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandWarranty> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandWarranty> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByWarrantyNo(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandWarranty> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByWarrantyNo2(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByWarrantyNo3(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandWarranty> findByPerilCode2(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByPriority2(int priority) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandWarranty> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandWarranty> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByInlandRef(String inlandRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandWarranty> findByPerilCode3(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandWarranty> findByInlandRef2(String inlandRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandWarranty> findByPerilCode4(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandWarranty> findByCountryCode4(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandWarranty> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandWarranty> findByInlandRef3(String inlandRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandWarranty> findByPerilCode5(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByWarrantyNo4(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandWarranty> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandWarranty> findByGrossWeightKg6(BigDecimal grossWeightKg) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandWarranty> findByWarrantyNo5(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByCountryCode5(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandWarranty> findByCountryCode6(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByLineCount2(int lineCount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandWarranty> findByLineCount3(int lineCount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandWarranty> findByPerilCode6(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandWarranty> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandWarranty> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandWarranty> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByCountryCode7(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByPerilCode7(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByPerilCode8(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByPerilCode9(String perilCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandWarranty> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandWarranty> findByCountryCode8(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandWarranty> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandWarranty> findByCountryCode9(String countryCode) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandWarranty> findByWarrantyNo6(String warrantyNo) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE WARRANTY_NO = ?";
        return jdbc.query(sql, MAPPER, warrantyNo);
    }

    public List<InlandWarranty> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT WARRANTY_NO, INLAND_REF, GROSS_WEIGHT_KG, PERIL_CODE, LINE_COUNT FROM QNM.INLAND_WARRANTY WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

}
