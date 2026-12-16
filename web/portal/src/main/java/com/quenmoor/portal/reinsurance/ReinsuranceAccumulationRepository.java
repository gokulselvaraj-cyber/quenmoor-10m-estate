/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAccumulationRepository - generated from the policy administration domain model; maintained by hand since 1995-04-11.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates reinsurance accumulation for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-08-17
 */
@Repository
public class ReinsuranceAccumulationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceAccumulation> MAPPER = (rs, row) -> {
        ReinsuranceAccumulation entity = new ReinsuranceAccumulation();
        entity.setAccumulationNo(rs.getString("ACCUMULATION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public ReinsuranceAccumulationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceAccumulation> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAccumulation> findByCountryCode(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByStatusCode(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByStatusCode2(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByCountryCode2(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByStatusCode3(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo2(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo3(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByRemarks(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAccumulation> findByStatusCode4(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo4(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByCountryCode3(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByStatusCode5(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAccumulation> findByContainerCount(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceAccumulation> findByStatusCode6(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByRemarks2(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAccumulation> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAccumulation> findByStatusCode7(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByCountryCode4(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo5(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByContainerCount2(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByRemarks3(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAccumulation> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<ReinsuranceAccumulation> findByCountryCode5(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByCountryCode6(String countryCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<ReinsuranceAccumulation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo6(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByStatusCode8(String statusCode) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceAccumulation> findByRemarks4(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo7(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAccumulation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo8(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByReinsuranceRef4(String reinsuranceRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAccumulation> findByAccumulationNo9(String accumulationNo) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE ACCUMULATION_NO = ?";
        return jdbc.query(sql, MAPPER, accumulationNo);
    }

    public List<ReinsuranceAccumulation> findByReinsuranceRef5(String reinsuranceRef) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceAccumulation> findByContainerCount3(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceAccumulation> findByContainerCount4(int containerCount) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading10(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading11(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading12(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceAccumulation> findByRemarks5(String remarks) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<ReinsuranceAccumulation> findByPortOfLoading13(String portOfLoading) {
        String sql = "SELECT ACCUMULATION_NO, REINSURANCE_REF, COUNTRY_CODE, TREATY_REF, RATE_PCT FROM QNM.REINSURANCE_ACCUMULATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
