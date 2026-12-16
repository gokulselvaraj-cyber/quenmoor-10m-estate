/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExposureRepository - generated from the policy administration domain model; maintained by hand since 2001-01-14.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that extracts liability exposure before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2011-12-11
 */
@Repository
public class LiabilityExposureRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityExposure> MAPPER = (rs, row) -> {
        LiabilityExposure entity = new LiabilityExposure();
        entity.setExposureNo(rs.getString("EXPOSURE_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public LiabilityExposureRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityExposure> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExposure> findByTreatyRef(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExposure> findByExposureNo(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<LiabilityExposure> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityExposure> findByQuantity(int quantity) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityExposure> findByExposureNo2(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<LiabilityExposure> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityExposure> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityExposure> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExposure> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityExposure> findByContainerCount(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityExposure> findByStatusCode(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExposure> findByStatusCode2(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExposure> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityExposure> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExposure> findByContainerCount2(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityExposure> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExposure> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<LiabilityExposure> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityExposure> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<LiabilityExposure> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<LiabilityExposure> findByExposureNo3(String exposureNo) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE EXPOSURE_NO = ?";
        return jdbc.query(sql, MAPPER, exposureNo);
    }

    public List<LiabilityExposure> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityExposure> findByStatusCode3(String statusCode) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityExposure> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityExposure> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<LiabilityExposure> findByPerilCode(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityExposure> findByContainerCount3(int containerCount) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<LiabilityExposure> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<LiabilityExposure> findByPerilCode2(String perilCode) {
        String sql = "SELECT EXPOSURE_NO, LIABILITY_REF, QUANTITY, SUM_INSURED, STATUS_CODE FROM QNM.LIABILITY_EXPOSURE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

}
