/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreIncidentRepository - generated from the policy administration domain model; maintained by hand since 2019-12-05.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that archives offshore incident for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-06-26
 */
@Repository
public class OffshoreIncidentRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreIncident> MAPPER = (rs, row) -> {
        OffshoreIncident entity = new OffshoreIncident();
        entity.setIncidentNo(rs.getString("INCIDENT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setLineCount(rs.getInt("LINE_COUNT"));
        entity.setPortOfLoading(rs.getString("PORT_OF_LOADING"));
        entity.setReserveAmount(rs.getBigDecimal("RESERVE_AMOUNT"));
        return entity;
    };

    public OffshoreIncidentRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreIncident> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreIncident> findByBrokerRef(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreIncident> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreIncident> findByTreatyRef(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreIncident> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreIncident> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreIncident> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreIncident> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreIncident> findByIncidentNo(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<OffshoreIncident> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreIncident> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreIncident> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreIncident> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreIncident> findByLineCount(int lineCount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreIncident> findByIncidentNo2(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<OffshoreIncident> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<OffshoreIncident> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreIncident> findByLineCount2(int lineCount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

    public List<OffshoreIncident> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreIncident> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreIncident> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreIncident> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreIncident> findByIncidentNo3(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<OffshoreIncident> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreIncident> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreIncident> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<OffshoreIncident> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreIncident> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreIncident> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreIncident> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreIncident> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreIncident> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreIncident> findByIncidentNo4(String incidentNo) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE INCIDENT_NO = ?";
        return jdbc.query(sql, MAPPER, incidentNo);
    }

    public List<OffshoreIncident> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<OffshoreIncident> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreIncident> findByLineCount3(int lineCount) {
        String sql = "SELECT INCIDENT_NO, OFFSHORE_REF, LIEN_FLAG, LINE_COUNT, PORT_OF_LOADING FROM QNM.OFFSHORE_INCIDENT WHERE LINE_COUNT = ?";
        return jdbc.query(sql, MAPPER, lineCount);
    }

}
