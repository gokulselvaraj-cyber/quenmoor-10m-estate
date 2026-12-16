/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCertificateRepository - generated from the policy administration domain model; maintained by hand since 2017-04-20.
 */
package com.quenmoor.portal.broker;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates broker certificate when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2010-06-12
 */
@Repository
public class BrokerCertificateRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerCertificate> MAPPER = (rs, row) -> {
        BrokerCertificate entity = new BrokerCertificate();
        entity.setCertificateNo(rs.getString("CERTIFICATE_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setContactEmail(rs.getString("CONTACT_EMAIL"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setVoyageRef(rs.getString("VOYAGE_REF"));
        return entity;
    };

    public BrokerCertificateRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerCertificate> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCertificate> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerCertificate> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerCertificate> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByPriority(int priority) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerCertificate> findByBrokerRef(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCertificate> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByContactEmail(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCertificate> findByVoyageRef(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerCertificate> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByContactEmail2(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCertificate> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByExpiryDate(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCertificate> findByStatusCode(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCertificate> findByCreatedTs6(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByPriority2(int priority) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<BrokerCertificate> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByExpiryDate2(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCertificate> findByExpiryDate3(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCertificate> findByStatusCode2(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCertificate> findByContainerCount(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCertificate> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCertificate> findByCreatedBy(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCertificate> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerCertificate> findByCreatedTs7(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByStatusCode3(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCertificate> findByCreatedBy2(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCertificate> findByContainerCount2(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCertificate> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByContactEmail3(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCertificate> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCertificate> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCertificate> findByExpiryDate4(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCertificate> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByCertificateNo(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<BrokerCertificate> findByCreatedTs8(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerCertificate> findByCreatedBy3(String createdBy) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<BrokerCertificate> findByContainerCount3(int containerCount) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<BrokerCertificate> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerCertificate> findByExpiryDate5(LocalDate expiryDate) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE EXPIRY_DATE = ?";
        return jdbc.query(sql, MAPPER, expiryDate);
    }

    public List<BrokerCertificate> findByLienFlag7(boolean lienFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerCertificate> findByStatusCode4(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCertificate> findByCreatedTs9(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findBySurveyorRef4(String surveyorRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerCertificate> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCertificate> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerCertificate> findByCertificateNo2(String certificateNo) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CERTIFICATE_NO = ?";
        return jdbc.query(sql, MAPPER, certificateNo);
    }

    public List<BrokerCertificate> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerCertificate> findByCreatedTs10(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<BrokerCertificate> findByStatusCode5(String statusCode) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE STATUS_CODE = ?";
        return jdbc.query(sql, MAPPER, statusCode);
    }

    public List<BrokerCertificate> findByContactEmail4(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCertificate> findByContactEmail5(String contactEmail) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<BrokerCertificate> findByCreatedTs11(Instant createdTs) {
        String sql = "SELECT CERTIFICATE_NO, BROKER_REF, CONTACT_EMAIL, REMARKS, EXPIRY_DATE FROM QNM.BROKER_CERTIFICATE WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
