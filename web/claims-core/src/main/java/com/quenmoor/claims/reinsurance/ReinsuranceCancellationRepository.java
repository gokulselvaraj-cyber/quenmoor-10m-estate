/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCancellationRepository - generated from the policy administration domain model; maintained by hand since 2025-09-15.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that re-rates reinsurance cancellation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2011-07-03
 */
@Repository
public class ReinsuranceCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<ReinsuranceCancellation> MAPPER = (rs, row) -> {
        ReinsuranceCancellation entity = new ReinsuranceCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setReinsuranceRef(rs.getString("REINSURANCE_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setStatusCode(rs.getString("STATUS_CODE"));
        return entity;
    };

    public ReinsuranceCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<ReinsuranceCancellation> findByPortOfLoading(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByReserveAmount(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findByContactEmail(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading2(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCancellation> findByCreatedBy(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByCurrencyCode(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCancellation> findByGrossWeightKg(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCancellation> findByCancellationNo2(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading3(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByReinsuranceRef(String reinsuranceRef) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCancellation> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCancellation> findByGrossWeightKg2(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCancellation> findByReserveAmount2(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading4(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading5(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByStatusCode(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findByGrossWeightKg3(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCancellation> findByCancellationNo3(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByStatusCode2(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<ReinsuranceCancellation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCancellation> findByCreatedBy4(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading6(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findByQuantity(int quantity) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCancellation> findByCancellationNo4(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading7(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByCurrencyCode2(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCancellation> findByReinsuranceRef2(String reinsuranceRef) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCancellation> findByStatusCode3(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findByCancellationNo5(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByReserveAmount3(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByCancellationNo6(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByQuantity2(int quantity) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCancellation> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findBySumInsured4(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByReinsuranceRef3(String reinsuranceRef) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE REINSURANCE_REF = ?";
        return jdbc.query(sql, MAPPER, reinsuranceRef);
    }

    public List<ReinsuranceCancellation> findByGrossWeightKg4(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCancellation> findBySumInsured5(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByReserveAmount4(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findByCreatedBy5(String createdBy) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<ReinsuranceCancellation> findByQuantity3(int quantity) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE QUANTITY = ?";
        return jdbc.query(sql, MAPPER, quantity);
    }

    public List<ReinsuranceCancellation> findByReserveAmount5(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findByCurrencyCode3(String currencyCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CURRENCY_CODE = ?";
        return jdbc.query(sql, MAPPER, currencyCode);
    }

    public List<ReinsuranceCancellation> findByCancellationNo7(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading8(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByGrossWeightKg5(BigDecimal grossWeightKg) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE GROSS_WEIGHT_KG = ?";
        return jdbc.query(sql, MAPPER, grossWeightKg);
    }

    public List<ReinsuranceCancellation> findByStatusCode4(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findByCancellationNo8(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByContactEmail6(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<ReinsuranceCancellation> findBySumInsured6(BigDecimal sumInsured) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<ReinsuranceCancellation> findByCancellationNo9(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<ReinsuranceCancellation> findByReserveAmount6(BigDecimal reserveAmount) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE RESERVE_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, reserveAmount);
    }

    public List<ReinsuranceCancellation> findByStatusCode5(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findByPortOfLoading9(String portOfLoading) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE PORT_OF_LOADING = ?";
        return jdbc.query(sql, MAPPER, portOfLoading);
    }

    public List<ReinsuranceCancellation> findByStatusCode6(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<ReinsuranceCancellation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<ReinsuranceCancellation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<ReinsuranceCancellation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CANCELLATION_NO, REINSURANCE_REF, CREATED_BY, CONTACT_EMAIL, UPDATED_TS FROM QNM.REINSURANCE_CANCELLATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
