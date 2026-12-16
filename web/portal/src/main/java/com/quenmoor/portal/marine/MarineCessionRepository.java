/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCessionRepository - generated from the policy administration domain model; maintained by hand since 2017-01-25.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads marine cession when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2006-07-07
 */
@Repository
public class MarineCessionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineCession> MAPPER = (rs, row) -> {
        MarineCession entity = new MarineCession();
        entity.setCessionNo(rs.getString("CESSION_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        return entity;
    };

    public MarineCessionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineCession> findByContactEmail(String contactEmail) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCession> findByCreatedBy(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByCessionNo(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByCessionNo2(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByContainerCount(int containerCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineCession> findByLineCount(int lineCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCession> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByRemarks(String remarks) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCession> findByCessionNo3(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByPerilCode(String perilCode) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineCession> findByCessionNo4(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByMarineRef(String marineRef) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCession> findByContainerCount2(int containerCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineCession> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCession> findByMarineRef2(String marineRef) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCession> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByContainerCount3(int containerCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineCession> findByLineCount2(int lineCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineCession> findByPerilCode2(String perilCode) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineCession> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineCession> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByPerilCode3(String perilCode) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineCession> findByCessionNo5(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByCessionNo6(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByMarineRef3(String marineRef) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCession> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCession> findByContainerCount4(int containerCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineCession> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineCession> findByMarineRef4(String marineRef) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCession> findByCessionNo7(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByCessionNo8(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByMarineRef5(String marineRef) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineCession> findByCreatedBy6(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByContainerCount5(int containerCount) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineCession> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<MarineCession> findByPerilCode4(String perilCode) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineCession> findByCessionNo9(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByRemarks2(String remarks) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineCession> findByCessionNo10(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

    public List<MarineCession> findByCreatedBy7(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByCreatedBy8(String createdBy) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineCession> findByCessionNo11(String cessionNo) {
        String sql = "SELECT CESSION_NO, MARINE_REF, LINE_COUNT, CREATED_BY, CONTAINER_COUNT FROM QNM.MARINE_CESSION WHERE CESSION_NO = ?";
        return jdbc.query(sql, MAPPER, cessionNo);
    }

}
