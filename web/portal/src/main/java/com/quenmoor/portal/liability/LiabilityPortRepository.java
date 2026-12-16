/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPortRepository - generated from the policy administration domain model; maintained by hand since 2000-08-25.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates liability port so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1997-03-28
 */
@Repository
public class LiabilityPortRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityPort> MAPPER = (rs, row) -> {
        LiabilityPort entity = new LiabilityPort();
        entity.setPortNo(rs.getString("PORT_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setQuantity(rs.getInt("QUANTITY"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public LiabilityPortRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityPort> findByInsuredName(String insuredName) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityPort> findByInsuredName2(String insuredName) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityPort> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPort> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPort> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPort> findByQuantity(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByCreatedBy(String createdBy) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityPort> findByQuantity2(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPort> findByLineCount(int lineCount) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPort> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPort> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPort> findByQuantity3(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByCreatedBy2(String createdBy) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityPort> findByInsuredName3(String insuredName) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityPort> findByPortNo(String portNo) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<LiabilityPort> findByQuantity4(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByInsuredName4(String insuredName) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityPort> findByPerilCode(String perilCode) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityPort> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPort> findByLineCount2(int lineCount) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPort> findByLineCount3(int lineCount) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPort> findByPortNo2(String portNo) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<LiabilityPort> findByVoyageRef(String voyageRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPort> findByQuantity5(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByPerilCode2(String perilCode) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityPort> findByLineCount4(int lineCount) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<LiabilityPort> findByInsuredName5(String insuredName) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityPort> findByCreatedBy3(String createdBy) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityPort> findByCreatedBy4(String createdBy) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<LiabilityPort> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityPort> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPort> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPort> findByQuantity6(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<LiabilityPort> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPort> findByPortNo3(String portNo) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE PORT_NO = ?";
        return jdbc.query(sql, MAPPER, portNo);
    }

    public List<LiabilityPort> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<LiabilityPort> findByQuantity7(int quantity) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<LiabilityPort> findByEffectiveDate5(LocalDate effectiveDate) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<LiabilityPort> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT PORT_NO, LIABILITY_REF, CREATED_TS, QUANTITY, EFFECTIVE_DATE FROM QNM.LIABILITY_PORT WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

}
