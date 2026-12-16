/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreEndorsementRepository - generated from the policy administration domain model; maintained by hand since 2009-05-25.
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
 * Component that re-rates offshore endorsement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2002-06-13
 */
@Repository
public class OffshoreEndorsementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreEndorsement> MAPPER = (rs, row) -> {
        OffshoreEndorsement entity = new OffshoreEndorsement();
        entity.setEndorsementNo(rs.getString("ENDORSEMENT_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setContainerCount(rs.getInt("CONTAINER_COUNT"));
        entity.setCargoClass(rs.getString("CARGO_CLASS"));
        entity.setInsuredName(rs.getString("INSURED_NAME"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        return entity;
    };

    public OffshoreEndorsementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreEndorsement> findByContainerCount(int containerCount) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreEndorsement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<OffshoreEndorsement> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreEndorsement> findByContainerCount2(int containerCount) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<OffshoreEndorsement> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<OffshoreEndorsement> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreEndorsement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreEndorsement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreEndorsement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreEndorsement> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<OffshoreEndorsement> findByTaxAmount(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreEndorsement> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreEndorsement> findByInsuredName(String insuredName) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreEndorsement> findByEndorsementNo(String endorsementNo) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE ENDORSEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, endorsementNo);
    }

    public List<OffshoreEndorsement> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<OffshoreEndorsement> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<OffshoreEndorsement> findByTaxAmount2(BigDecimal taxAmount) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE TAX_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, taxAmount);
    }

    public List<OffshoreEndorsement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreEndorsement> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreEndorsement> findByCargoClass(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreEndorsement> findByCargoClass2(String cargoClass) {
        String sql = "SELECT ENDORSEMENT_NO, OFFSHORE_REF, CONTAINER_COUNT, CARGO_CLASS, INSURED_NAME FROM QNM.OFFSHORE_ENDORSEMENT WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

}
