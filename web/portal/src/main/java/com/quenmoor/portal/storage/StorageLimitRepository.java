/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLimitRepository - generated from the policy administration domain model; maintained by hand since 2023-06-24.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives storage limit for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1995-11-25
 */
@Repository
public class StorageLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<StorageLimit> MAPPER = (rs, row) -> {
        StorageLimit entity = new StorageLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setStorageRef(rs.getString("STORAGE_REF"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public StorageLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<StorageLimit> findByVesselName(String vesselName) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<StorageLimit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<StorageLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<StorageLimit> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageLimit> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLimit> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageLimit> findByLimitNo2(String limitNo) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<StorageLimit> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<StorageLimit> findByPerilCode(String perilCode) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<StorageLimit> findByVoyageRef(String voyageRef) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<StorageLimit> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<StorageLimit> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageLimit> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLimit> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLimit> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<StorageLimit> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<StorageLimit> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<StorageLimit> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<StorageLimit> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT LIMIT_NO, STORAGE_REF, SUM_INSURED, RATE_PCT, CONTACT_EMAIL FROM QNM.STORAGE_LIMIT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

}
