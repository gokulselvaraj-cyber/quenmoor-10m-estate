/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreVoyageRepository - generated from the policy administration domain model; maintained by hand since 1996-06-04.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens offshore voyage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2000-10-24
 */
@Repository
public class OffshoreVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreVoyage> MAPPER = (rs, row) -> {
        OffshoreVoyage entity = new OffshoreVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        return entity;
    };

    public OffshoreVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreVoyage> findByRemarks(String remarks) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreVoyage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreVoyage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreVoyage> findByCountryCode(String countryCode) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<OffshoreVoyage> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreVoyage> findByCountryCode2(String countryCode) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreVoyage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreVoyage> findByQuantity(int quantity) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreVoyage> findByCountryCode3(String countryCode) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreVoyage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<OffshoreVoyage> findByRemarks2(String remarks) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreVoyage> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreVoyage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreVoyage> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<OffshoreVoyage> findByCountryCode4(String countryCode) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreVoyage> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreVoyage> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT VOYAGE_NO, OFFSHORE_REF, COUNTRY_CODE, GROSS_AMOUNT, REMARKS FROM QNM.OFFSHORE_VOYAGE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

}
