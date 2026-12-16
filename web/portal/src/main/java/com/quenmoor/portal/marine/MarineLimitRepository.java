/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLimitRepository - generated from the policy administration domain model; maintained by hand since 2014-02-27.
 */
package com.quenmoor.portal.marine;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that posts marine limit for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2014-10-17
 */
@Repository
public class MarineLimitRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineLimit> MAPPER = (rs, row) -> {
        MarineLimit entity = new MarineLimit();
        entity.setLimitNo(rs.getString("LIMIT_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setTreatyRef(rs.getString("TREATY_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        return entity;
    };

    public MarineLimitRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineLimit> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLimit> findByTreatyRef(String treatyRef) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineLimit> findByLimitNo(String limitNo) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE LIMIT_NO = ?";
        return jdbc.query(sql, MAPPER, limitNo);
    }

    public List<MarineLimit> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLimit> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineLimit> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLimit> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<MarineLimit> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<MarineLimit> findByCountryCode(String countryCode) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineLimit> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineLimit> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineLimit> findByCountryCode2(String countryCode) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineLimit> findByVesselName(String vesselName) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<MarineLimit> findByCountryCode3(String countryCode) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE COUNTRY_CODE = ?";
        return jdbc.query(sql, MAPPER, countryCode);
    }

    public List<MarineLimit> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineLimit> findByInsuredName(String insuredName) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineLimit> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineLimit> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<MarineLimit> findByRemarks(String remarks) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineLimit> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT LIMIT_NO, MARINE_REF, PORT_OF_LOADING, BROKER_REF, TREATY_REF FROM QNM.MARINE_LIMIT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

}
