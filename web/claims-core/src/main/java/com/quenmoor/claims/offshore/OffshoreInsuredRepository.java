/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInsuredRepository - generated from the policy administration domain model; maintained by hand since 2025-02-19.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts offshore insured ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1997-07-28
 */
@Repository
public class OffshoreInsuredRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreInsured> MAPPER = (rs, row) -> {
        OffshoreInsured entity = new OffshoreInsured();
        entity.setInsuredNo(rs.getString("INSURED_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public OffshoreInsuredRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreInsured> findByInsuredNo(String insuredNo) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<OffshoreInsured> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreInsured> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreInsured> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreInsured> findByQuantity(int quantity) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreInsured> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreInsured> findByCargoClass(String cargoClass) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreInsured> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInsured> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreInsured> findByContainerCount(int containerCount) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreInsured> findByQuantity2(int quantity) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreInsured> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreInsured> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreInsured> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreInsured> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreInsured> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreInsured> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreInsured> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreInsured> findByCargoClass2(String cargoClass) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreInsured> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<OffshoreInsured> findByQuantity3(int quantity) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreInsured> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreInsured> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreInsured> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInsured> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInsured> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreInsured> findByCargoClass3(String cargoClass) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreInsured> findByCargoClass4(String cargoClass) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreInsured> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreInsured> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreInsured> findByInsuredNo2(String insuredNo) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE INSURED_NO = ?";
        return jdbc.query(sql, MAPPER, insuredNo);
    }

    public List<OffshoreInsured> findByCargoClass5(String cargoClass) {
        String sql = "SELECT INSURED_NO, OFFSHORE_REF, SUM_INSURED, CONTAINER_COUNT, CONTACT_EMAIL FROM QNM.OFFSHORE_INSURED WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
