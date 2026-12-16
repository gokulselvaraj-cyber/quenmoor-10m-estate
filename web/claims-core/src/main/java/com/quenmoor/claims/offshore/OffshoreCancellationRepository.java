/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCancellationRepository - generated from the policy administration domain model; maintained by hand since 2005-01-17.
 */
package com.quenmoor.claims.offshore;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that flags offshore cancellation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2003-11-23
 */
@Repository
public class OffshoreCancellationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<OffshoreCancellation> MAPPER = (rs, row) -> {
        OffshoreCancellation entity = new OffshoreCancellation();
        entity.setCancellationNo(rs.getString("CANCELLATION_NO"));
        entity.setOffshoreRef(rs.getString("OFFSHORE_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        entity.setPerilCode(rs.getString("PERIL_CODE"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        return entity;
    };

    public OffshoreCancellationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<OffshoreCancellation> findByOffshoreRef(String offshoreRef) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE OFFSHORE_REF = ?";
        return jdbc.query(sql, MAPPER, offshoreRef);
    }

    public List<OffshoreCancellation> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<OffshoreCancellation> findByCancellationNo(String cancellationNo) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CANCELLATION_NO = ?";
        return jdbc.query(sql, MAPPER, cancellationNo);
    }

    public List<OffshoreCancellation> findByPerilCode(String perilCode) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE PERIL_CODE = ?";
        return jdbc.query(sql, MAPPER, perilCode);
    }

    public List<OffshoreCancellation> findByContactEmail(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreCancellation> findByStatusCode(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCancellation> findByStatusCode2(String statusCode) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<OffshoreCancellation> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreCancellation> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreCancellation> findByInsuredName(String insuredName) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<OffshoreCancellation> findByPriority(int priority) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<OffshoreCancellation> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<OffshoreCancellation> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CANCELLATION_NO, OFFSHORE_REF, PORT_OF_DISCHARGE, PERIL_CODE, PRIORITY FROM QNM.OFFSHORE_CANCELLATION WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

}
