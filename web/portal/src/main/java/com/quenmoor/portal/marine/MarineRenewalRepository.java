/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRenewalRepository - generated from the policy administration domain model; maintained by hand since 2005-06-27.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates marine renewal for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2020-12-06
 */
@Repository
public class MarineRenewalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineRenewal> MAPPER = (rs, row) -> {
        MarineRenewal entity = new MarineRenewal();
        entity.setRenewalNo(rs.getString("RENEWAL_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setGrossAmount(rs.getBigDecimal("GROSS_AMOUNT"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        return entity;
    };

    public MarineRenewalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineRenewal> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByContactEmail(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByInsuredName(String insuredName) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRenewal> findByGrossAmount(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByInsuredName2(String insuredName) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRenewal> findByRenewalNo(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByGrossAmount2(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByInsuredName3(String insuredName) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRenewal> findByGrossAmount3(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByContactEmail2(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByMarineRef(String marineRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRenewal> findByRenewalNo2(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByRenewalNo3(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineRenewal> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByInsuredName4(String insuredName) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRenewal> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByContactEmail3(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByInsuredName5(String insuredName) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<MarineRenewal> findByGrossAmount4(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByMarineRef2(String marineRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRenewal> findByGrossAmount5(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByRenewalNo4(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByMarineRef3(String marineRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRenewal> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineRenewal> findByContactEmail4(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineRenewal> findByCreatedTs3(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineRenewal> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineRenewal> findByCreatedTs4(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineRenewal> findByContactEmail5(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByRenewalNo5(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRenewal> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRenewal> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByGrossAmount6(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRenewal> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByGrossAmount7(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByContactEmail6(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByCancelledFlag6(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByMarineRef4(String marineRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineRenewal> findByGrossAmount8(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineRenewal> findByCancelledFlag7(boolean cancelledFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<MarineRenewal> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<MarineRenewal> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRenewal> findByVoyageRef8(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByVoyageRef9(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByGrossAmount9(BigDecimal grossAmount) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE GROSS_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, grossAmount);
    }

    public List<MarineRenewal> findByVoyageRef10(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByVoyageRef11(String voyageRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineRenewal> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<MarineRenewal> findByRenewalNo6(String renewalNo) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE RENEWAL_NO = ?";
        return jdbc.query(sql, MAPPER, renewalNo);
    }

    public List<MarineRenewal> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<MarineRenewal> findByContactEmail7(String contactEmail) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineRenewal> findByCreatedTs5(Instant createdTs) {
        String sql = "SELECT RENEWAL_NO, MARINE_REF, CREATED_TS, GROSS_AMOUNT, BROKER_REF FROM QNM.MARINE_RENEWAL WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

}
