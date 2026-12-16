/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCertificateRepository - generated from the policy administration domain model; maintained by hand since 2009-03-20.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates fleet certificate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2017-03-05
 */
@Repository
public class FleetCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetCertificate> MAPPER = (rs, row) -> {
        FleetCertificate entity = new FleetCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCountryCode(rs.getString("COUNTRY_CODE"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        return entity;
    };

    public FleetCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetCertificate> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByContactEmail(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCertificate> findByCountryCode(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByInsuredName(String insuredName) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCertificate> findByCountryCode2(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByInsuredName2(String insuredName) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCertificate> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByInsuredName3(String insuredName) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCertificate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<FleetCertificate> findByCountryCode3(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCertificate> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByInsuredName4(String insuredName) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCertificate> findByFleetRef(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCertificate> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<FleetCertificate> findByCurrencyCode4(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByFleetRef2(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByCurrencyCode5(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByFleetRef3(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<FleetCertificate> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByCountryCode4(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByCertificateNo3(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<FleetCertificate> findByFleetRef4(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByCurrencyCode6(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByCurrencyCode7(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCertificate> findByCurrencyCode8(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByFleetRef5(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByCurrencyCode9(String currencyCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<FleetCertificate> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCertificate> findByFleetRef6(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCertificate> findByUpdatedTs9(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByCountryCode5(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCertificate> findByFleetRef7(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByFleetRef8(String fleetRef) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetCertificate> findByUpdatedTs10(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByInsuredName5(String insuredName) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetCertificate> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCertificate> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<FleetCertificate> findByUpdatedTs11(Instant updatedTs) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetCertificate> findByCertificateNo4(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<FleetCertificate> findByCountryCode6(String countryCode) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<FleetCertificate> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<FleetCertificate> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CERTIFICATE_NO, FLEET_REF, COUNTRY_CODE, PORT_OF_LOADING, GROSS_AMOUNT FROM QNM.FLEET_CERTIFICATE WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

}
