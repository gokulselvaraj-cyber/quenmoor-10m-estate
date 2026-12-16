/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreTreatyRepository - generated from the policy administration domain model; maintained by hand since 2011-09-26.
 */
package com.quenmoor.portal.offshore;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that loads offshore treaty for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2011-12-21
 */
@Repository
public class OffshoreTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreTreaty> MAPPER = (rs, row) -> {
        OffshoreTreaty entity = new OffshoreTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public OffshoreTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreTreaty> findByTreatyRef(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByCountryCode(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByPerilCode(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByCountryCode2(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByPerilCode2(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByPerilCode3(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByCountryCode3(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByCountryCode4(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByQuantity(int quantity) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreTreaty> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreTreaty> findByQuantity2(int quantity) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreTreaty> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByCreatedBy(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByPerilCode4(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByPerilCode5(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByTreatyNo4(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByCountryCode5(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByPerilCode6(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByCreatedBy2(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByCreatedBy3(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByCreatedBy4(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByCreatedBy5(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByTreatyNo5(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreTreaty> findByCountryCode6(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByQuantity3(int quantity) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreTreaty> findByPerilCode7(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreTreaty> findByTreatyNo6(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByPerilCode8(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByTreatyNo7(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByCreatedBy6(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByCountryCode7(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByTreatyNo8(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByCreatedBy7(String createdBy) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<OffshoreTreaty> findByPerilCode9(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByCountryCode8(String countryCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<OffshoreTreaty> findByTreatyNo9(String treatyNo) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<OffshoreTreaty> findByPerilCode10(String perilCode) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreTreaty> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreTreaty> findByQuantity4(int quantity) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreTreaty> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT TREATY_NO, OFFSHORE_REF, CREATED_TS, PERIL_CODE, TREATY_REF FROM QNM.OFFSHORE_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
