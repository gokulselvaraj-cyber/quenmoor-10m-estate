/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAllocationRepository - generated from the policy administration domain model; maintained by hand since 2012-07-21.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads inland allocation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2007-07-12
 */
@Repository
public class InlandAllocationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandAllocation> MAPPER = (rs, row) -> {
        InlandAllocation entity = new InlandAllocation();
        entity.setAllocationNo(rs.getString("ALLOCATION_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setGrossWeightKg(rs.getBigDecimal("GROSS_WEIGHT_KG"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public InlandAllocationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandAllocation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAllocation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAllocation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandAllocation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByInlandRef(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByAllocationNo(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<InlandAllocation> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByContainerCount(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandAllocation> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAllocation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAllocation> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByAllocationNo2(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<InlandAllocation> findByInlandRef2(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByInlandRef3(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAllocation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByAllocationNo3(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<InlandAllocation> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<InlandAllocation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandAllocation> findByInlandRef4(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAllocation> findByContainerCount3(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandAllocation> findByInlandRef5(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByInlandRef6(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByContainerCount4(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandAllocation> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByAllocationNo4(String allocationNo) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE ALLOCATION_NO = ?";
        return jdbc.query(sql, MAPPER, allocationNo);
    }

    public List<InlandAllocation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAllocation> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByInlandRef7(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByInlandRef8(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAllocation> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByContainerCount5(int containerCount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandAllocation> findByCancelledFlag8(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandAllocation> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandAllocation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAllocation> findByInlandRef9(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByInlandRef10(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAllocation> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandAllocation> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<InlandAllocation> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<InlandAllocation> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<InlandAllocation> findByCancelledFlag9(boolean cancelledFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandAllocation> findByInlandRef11(String inlandRef) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandAllocation> findByApprovedFlag8(boolean approvedFlag) {
        String sql = "SELECT ALLOCATION_NO, INLAND_REF, DEDUCTIBLE_AMOUNT, LIEN_FLAG, GROSS_WEIGHT_KG FROM QNM.INLAND_ALLOCATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

}
