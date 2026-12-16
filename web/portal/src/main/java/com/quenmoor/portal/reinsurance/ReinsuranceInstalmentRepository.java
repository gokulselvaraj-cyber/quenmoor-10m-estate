/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInstalmentRepository - generated from the policy administration domain model; maintained by hand since 2016-04-21.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens reinsurance instalment for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2013-06-20
 */
@Repository
public class ReinsuranceInstalmentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceInstalment> MAPPER = (rs, row) -> {
        ReinsuranceInstalment entity = new ReinsuranceInstalment();
        entity.setInstalmentNo(rs.getString("INSTALMENT_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setTaxAmount(rs.getBigDecimal("TAX_AMOUNT"));
        return entity;
    };

    public ReinsuranceInstalmentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceInstalment> findByStatusCode(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByStatusCode2(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByContainerCount(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceInstalment> findByContactEmail(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInstalment> findByContainerCount2(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceInstalment> findByContactEmail2(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInstalment> findByStatusCode3(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByContactEmail3(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInstalment> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceInstalment> findByInstalmentNo(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<ReinsuranceInstalment> findByInstalmentNo2(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<ReinsuranceInstalment> findByContainerCount3(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceInstalment> findByCreatedBy(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInstalment> findByStatusCode4(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInstalment> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInstalment> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceInstalment> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInstalment> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInstalment> findByInstalmentNo3(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<ReinsuranceInstalment> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<ReinsuranceInstalment> findByInstalmentNo4(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<ReinsuranceInstalment> findByContainerCount4(int containerCount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceInstalment> findByContactEmail4(String contactEmail) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceInstalment> findByInstalmentNo5(String instalmentNo) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE INSTALMENT_NO = ?";
        return jdbc.query(sql, MAPPER, instalmentNo);
    }

    public List<ReinsuranceInstalment> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceInstalment> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<ReinsuranceInstalment> findByStatusCode5(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByStatusCode6(String statusCode) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceInstalment> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT INSTALMENT_NO, REINSURANCE_REF, CONTAINER_COUNT, DEDUCTIBLE_AMOUNT, LIEN_FLAG FROM QNM.REINSURANCE_INSTALMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

}
