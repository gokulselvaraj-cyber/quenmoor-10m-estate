/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandIncidentRepository - generated from the policy administration domain model; maintained by hand since 2016-04-22.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that screens inland incident once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2001-02-27
 */
@Repository
public class InlandIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandIncident> MAPPER = (rs, row) -> {
        InlandIncident entity = new InlandIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public InlandIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandIncident> findByInlandRef(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandIncident> findByInlandRef2(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findByCreatedBy(String createdBy) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandIncident> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandIncident> findByCountryCode(String countryCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandIncident> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandIncident> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandIncident> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandIncident> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandIncident> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<InlandIncident> findByInlandRef3(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandIncident> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByCountryCode2(String countryCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandIncident> findByCountryCode3(String countryCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandIncident> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByStatusCode(String statusCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandIncident> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandIncident> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandIncident> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByInlandRef4(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findByInlandRef5(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByCountryCode4(String countryCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<InlandIncident> findByStatusCode2(String statusCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandIncident> findByPerilCode(String perilCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandIncident> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<InlandIncident> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandIncident> findByStatusCode3(String statusCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandIncident> findByExpiryDate6(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandIncident> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<InlandIncident> findByCreatedBy2(String createdBy) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<InlandIncident> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandIncident> findByExpiryDate7(LocalDate expiryDate) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<InlandIncident> findByPerilCode2(String perilCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<InlandIncident> findByStatusCode4(String statusCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<InlandIncident> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByCountryCode5(String countryCode) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<InlandIncident> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<InlandIncident> findByInlandRef6(String inlandRef) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandIncident> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<InlandIncident> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<InlandIncident> findByCreatedBy3(String createdBy) {
        String sql = "SELECT INCIDENT_NO, INLAND_REF, UPDATED_TS, COUNTRY_CODE, PORT_OF_LOADING FROM QNM.INLAND_INCIDENT WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

}
