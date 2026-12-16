/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreReserveRepository - generated from the policy administration domain model; maintained by hand since 2024-04-28.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that validates offshore reserve ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2016-12-28
 */
@Repository
public class OffshoreReserveRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreReserve> MAPPER = (rs, row) -> {
        OffshoreReserve entity = new OffshoreReserve();
        entity.setReserveNo(rs.getString("RESERVE_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setDeductibleAmount(rs.getBigDecimal("DEDUCTIBLE_AMOUNT"));
        entity.setRatePct(rs.getBigDecimal("RATE_PCT"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        return entity;
    };

    public OffshoreReserveRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreReserve> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByRemarks(String remarks) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreReserve> findByReserveNo(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByContactEmail(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByDeductibleAmount(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByOffshoreRef2(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByQuantity(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreReserve> findByOffshoreRef3(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByDeductibleAmount2(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreReserve> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<OffshoreReserve> findByOffshoreRef4(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByReserveNo2(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByOffshoreRef5(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByQuantity2(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByCargoClass(String cargoClass) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreReserve> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByReserveNo3(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByRatePct4(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByDeductibleAmount3(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByReserveNo4(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByContactEmail5(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByRemarks2(String remarks) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreReserve> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByDeductibleAmount4(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByRatePct5(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByCargoClass2(String cargoClass) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreReserve> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<OffshoreReserve> findByContactEmail6(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByDeductibleAmount5(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByQuantity3(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findByRatePct6(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByQuantity4(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findByReserveNo5(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByDeductibleAmount6(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByDeductibleAmount7(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByQuantity5(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findByOffshoreRef6(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreReserve> findByReserveNo6(String reserveNo) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RESERVE_NO = ?";
        return jdbc.query(sql, MAPPER, reserveNo);
    }

    public List<OffshoreReserve> findByOffshoreRef7(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findBySurveyorRef5(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByDeductibleAmount8(BigDecimal deductibleAmount) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE DEDUCTIBLE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, deductibleAmount);
    }

    public List<OffshoreReserve> findByQuantity6(int quantity) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<OffshoreReserve> findBySurveyorRef6(String surveyorRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<OffshoreReserve> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<OffshoreReserve> findByContactEmail7(String contactEmail) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreReserve> findByRatePct7(BigDecimal ratePct) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<OffshoreReserve> findByRemarks3(String remarks) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<OffshoreReserve> findByOffshoreRef8(String offshoreRef) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreReserve> findByCargoClass3(String cargoClass) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE CARGO_CLASS = ?";
        return jdbc.query(sql, MAPPER, cargoClass);
    }

    public List<OffshoreReserve> findByRemarks4(String remarks) {
        String sql = "SELECT RESERVE_NO, OFFSHORE_REF, DEDUCTIBLE_AMOUNT, RATE_PCT, CONTACT_EMAIL FROM QNM.OFFSHORE_RESERVE WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

}
