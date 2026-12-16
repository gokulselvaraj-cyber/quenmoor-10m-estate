/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineVoyageRepository - generated from the policy administration domain model; maintained by hand since 2011-11-15.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that enriches marine voyage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2000-01-03
 */
@Repository
public class MarineVoyageRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineVoyage> MAPPER = (rs, row) -> {
        MarineVoyage entity = new MarineVoyage();
        entity.setVoyageNo(rs.getString("VOYAGE_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        return entity;
    };

    public MarineVoyageRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineVoyage> findByContactEmail(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineVoyage> findByCargoClass(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineVoyage> findByPriority(int priority) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineVoyage> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByPerilCode(String perilCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineVoyage> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByCargoClass2(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineVoyage> findByContainerCount(int containerCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineVoyage> findByTreatyRef(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByContainerCount2(int containerCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineVoyage> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByContactEmail2(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineVoyage> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByPerilCode2(String perilCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineVoyage> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByCountryCode(String countryCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineVoyage> findByLineCount(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByLineCount2(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByPerilCode3(String perilCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineVoyage> findByPerilCode4(String perilCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<MarineVoyage> findByVoyageNo(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<MarineVoyage> findByLineCount3(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByTaxAmount3(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByCargoClass3(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineVoyage> findByTaxAmount4(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByMarineRef(String marineRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVoyage> findByContactEmail3(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineVoyage> findByLineCount4(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineVoyage> findByLineCount5(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineVoyage> findByMarineRef2(String marineRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVoyage> findByMarineRef3(String marineRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVoyage> findByTaxAmount5(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByCargoClass4(String cargoClass) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<MarineVoyage> findByCountryCode2(String countryCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineVoyage> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineVoyage> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByContactEmail4(String contactEmail) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineVoyage> findByContainerCount3(int containerCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<MarineVoyage> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByLineCount6(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByCountryCode3(String countryCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineVoyage> findByCountryCode4(String countryCode) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineVoyage> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineVoyage> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByVoyageNo2(String voyageNo) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE VOYAGE_NO = ?";
        return jdbc.query(sql, MAPPER, voyageNo);
    }

    public List<MarineVoyage> findByMarineRef4(String marineRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineVoyage> findByTaxAmount6(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByPriority2(int priority) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineVoyage> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineVoyage> findByTaxAmount7(BigDecimal taxAmount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<MarineVoyage> findByPriority3(int priority) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineVoyage> findByLineCount7(int lineCount) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<MarineVoyage> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineVoyage> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT VOYAGE_NO, MARINE_REF, LINE_COUNT, COUNTRY_CODE, PRIORITY FROM QNM.MARINE_VOYAGE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

}
