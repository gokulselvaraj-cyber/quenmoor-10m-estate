/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInspectionRepository - generated from the policy administration domain model; maintained by hand since 2015-12-05.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates offshore inspection for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2000-12-15
 */
@Repository
public class OffshoreInspectionRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreInspection> MAPPER = (rs, row) -> {
        OffshoreInspection entity = new OffshoreInspection();
        entity.setInspectionNo(rs.getString("INSPECTION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        return entity;
    };

    public OffshoreInspectionRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreInspection> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreInspection> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInspection> findByInsuredName(String insuredName) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreInspection> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInspection> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreInspection> findByQuantity(int quantity) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreInspection> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreInspection> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreInspection> findByCountryCode(String countryCode) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreInspection> findByStatusCode(String statusCode) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreInspection> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT INSPECTION_NO, OFFSHORE_REF, STATUS_CODE, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INSPECTION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

}
