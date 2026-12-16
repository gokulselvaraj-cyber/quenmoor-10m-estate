/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityLineslipRepository - generated from the policy administration domain model; maintained by hand since 2012-07-10.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that reports on liability lineslip once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2021-10-13
 */
@Repository
public class LiabilityLineslipRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<LiabilityLineslip> MAPPER = (rs, row) -> {
        LiabilityLineslip entity = new LiabilityLineslip();
        entity.setLineslipNo(rs.getString("LINESLIP_NO"));
        entity.setLiabilityRef(rs.getString("LIABILITY_REF"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        return entity;
    };

    public LiabilityLineslipRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<LiabilityLineslip> findByPerilCode(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByLineslipNo(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByLineslipNo2(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByCountryCode(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLineslip> findByLineslipNo3(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByStatusCode(String statusCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityLineslip> findByStatusCode2(String statusCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityLineslip> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLineslip> findByPerilCode2(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByPerilCode3(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByStatusCode3(String statusCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityLineslip> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByLiabilityRef(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByCountryCode2(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByCargoClass(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByCountryCode3(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLineslip> findByCountryCode4(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByCargoClass2(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByPerilCode4(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByCargoClass3(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByCountryCode5(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByLineslipNo4(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByInsuredName(String insuredName) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityLineslip> findByStatusCode4(String statusCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<LiabilityLineslip> findByLiabilityRef2(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByLiabilityRef3(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByPerilCode5(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByCountryCode6(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByCountryCode7(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByCargoClass4(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByLiabilityRef4(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByCargoClass5(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByInsuredName2(String insuredName) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityLineslip> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<LiabilityLineslip> findByCountryCode8(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByCountryCode9(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByInsuredName3(String insuredName) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityLineslip> findByCargoClass6(String cargoClass) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<LiabilityLineslip> findByLiabilityRef5(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLineslip> findByCountryCode10(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByLiabilityRef6(String liabilityRef) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LIABILITY_REF = ?";
        return jdbc.query(sql, MAPPER, liabilityRef);
    }

    public List<LiabilityLineslip> findByLineslipNo5(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByCountryCode11(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByInsuredName4(String insuredName) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityLineslip> findByLineslipNo6(String lineslipNo) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE LINESLIP_NO = ?";
        return jdbc.query(sql, MAPPER, lineslipNo);
    }

    public List<LiabilityLineslip> findByPerilCode6(String perilCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<LiabilityLineslip> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<LiabilityLineslip> findByInsuredName5(String insuredName) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<LiabilityLineslip> findByCountryCode12(String countryCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<LiabilityLineslip> findByStatusCode5(String statusCode) {
        String sql = "SELECT LINESLIP_NO, LIABILITY_REF, INSURED_NAME, STATUS_CODE, COUNTRY_CODE FROM QNM.LIABILITY_LINESLIP WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

}
