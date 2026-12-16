/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineSalvageRepository - generated from the policy administration domain model; maintained by hand since 2025-07-20.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves marine salvage for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2010-09-20
 */
@Repository
public class MarineSalvageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineSalvage> MAPPER = (rs, row) -> {
        MarineSalvage entity = new MarineSalvage();
        entity.setSalvageNo(rs.getString("SALVAGE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public MarineSalvageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineSalvage> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByCreatedBy(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByCountryCode(String countryCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineSalvage> findByPriority(int priority) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineSalvage> findByCreatedBy2(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByCreatedBy3(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByStatusCode(String statusCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineSalvage> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByCountryCode2(String countryCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineSalvage> findByPriority2(int priority) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineSalvage> findByContactEmail(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineSalvage> findByLineCount(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findBySalvageNo(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<MarineSalvage> findByPriority3(int priority) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineSalvage> findByCreatedBy4(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByCreatedBy5(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findBySalvageNo2(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<MarineSalvage> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByLineCount2(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByPriority4(int priority) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineSalvage> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByMarineRef(String marineRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineSalvage> findBySalvageNo3(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<MarineSalvage> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByCountryCode3(String countryCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineSalvage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByCreatedBy6(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findBySalvageNo4(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<MarineSalvage> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineSalvage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByLineCount3(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findByCreatedBy7(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByLineCount4(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByCountryCode4(String countryCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineSalvage> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<MarineSalvage> findByCreatedBy8(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findByLineCount5(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findByStatusCode2(String statusCode) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<MarineSalvage> findByCreatedBy9(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<MarineSalvage> findBySalvageNo5(String salvageNo) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE SALVAGE_NO = ?";
        return jdbc.query(sql, MAPPER, salvageNo);
    }

    public List<MarineSalvage> findByLienFlag8(boolean lienFlag) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineSalvage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineSalvage> findByLineCount6(int lineCount) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineSalvage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineSalvage> findByCreatedBy10(String createdBy) {
        String sql = "SELECT SALVAGE_NO, MARINE_REF, STATUS_CODE, CREATED_BY, LINE_COUNT FROM QNM.MARINE_SALVAGE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
