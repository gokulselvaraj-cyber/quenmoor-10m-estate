/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSalvageRepository - generated from the policy administration domain model; maintained by hand since 2016-02-01.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads inland salvage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1998-10-09
 */
@Repository
public class InlandSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandSalvage> MAPPER = (rs, row) -> {
        InlandSalvage entity = new InlandSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public InlandSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandSalvage> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandSalvage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandSalvage> findByInlandRef(String inlandRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSalvage> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByCargoClass(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandSalvage> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<InlandSalvage> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandSalvage> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandSalvage> findByCargoClass2(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandSalvage> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByLineCount(int lineCount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandSalvage> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandSalvage> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSalvage> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandSalvage> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByStatusCode(String statusCode) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandSalvage> findByInlandRef2(String inlandRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSalvage> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandSalvage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandSalvage> findByStatusCode2(String statusCode) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandSalvage> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandSalvage> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandSalvage> findByInlandRef3(String inlandRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSalvage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandSalvage> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandSalvage> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSalvage> findByStatusCode3(String statusCode) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandSalvage> findByStatusCode4(String statusCode) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandSalvage> findByInsuredName(String insuredName) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<InlandSalvage> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<InlandSalvage> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandSalvage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<InlandSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<InlandSalvage> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandSalvage> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandSalvage> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSalvage> findByStatusCode5(String statusCode) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandSalvage> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<InlandSalvage> findByCargoClass3(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<InlandSalvage> findByLineCount2(int lineCount) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<InlandSalvage> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandSalvage> findByCargoClass4(String cargoClass) {
        String sql = "SELECT SALVAGE_NO, INLAND_REF, STATUS_CODE, GROSS_WEIGHT_KG, INSURED_NAME FROM QNM.INLAND_SALVAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
