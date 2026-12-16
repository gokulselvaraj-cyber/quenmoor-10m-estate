/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReconciliationRepository - generated from the policy administration domain model; maintained by hand since 2005-06-14.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates broker reconciliation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2024-02-27
 */
@Repository
public class BrokerReconciliationRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<BrokerReconciliation> MAPPER = (rs, row) -> {
        BrokerReconciliation entity = new BrokerReconciliation();
        entity.setReconciliationNo(rs.getString("RECONCILIATION_NO"));
        entity.setBrokerRef(rs.getString("BROKER_REF"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setSurveyorRef(rs.getString("SURVEYOR_REF"));
        entity.setPortOfDischarge(rs.getString("PORT_OF_DISCHARGE"));
        return entity;
    };

    public BrokerReconciliationRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<BrokerReconciliation> findByReconciliationNo(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<BrokerReconciliation> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findByRatePct(BigDecimal ratePct) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReconciliation> findByRatePct2(BigDecimal ratePct) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReconciliation> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findBySurveyorRef(String surveyorRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerReconciliation> findByRatePct3(BigDecimal ratePct) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RATE_PCT = ?";
        return jdbc.query(sql, MAPPER, ratePct);
    }

    public List<BrokerReconciliation> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findByBrokerRef(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByVoyageRef(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReconciliation> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReconciliation> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerReconciliation> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByReconciliationNo2(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<BrokerReconciliation> findByReconciliationNo3(String reconciliationNo) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE RECONCILIATION_NO = ?";
        return jdbc.query(sql, MAPPER, reconciliationNo);
    }

    public List<BrokerReconciliation> findByVoyageRef5(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReconciliation> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByVoyageRef6(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByVoyageRef7(String voyageRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<BrokerReconciliation> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<BrokerReconciliation> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findBySurveyorRef2(String surveyorRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

    public List<BrokerReconciliation> findByBrokerRef5(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByBrokerRef6(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<BrokerReconciliation> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findByBrokerRef7(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<BrokerReconciliation> findByBrokerRef8(String brokerRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<BrokerReconciliation> findByLienFlag6(boolean lienFlag) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<BrokerReconciliation> findBySurveyorRef3(String surveyorRef) {
        String sql = "SELECT RECONCILIATION_NO, BROKER_REF, LIEN_FLAG, CANCELLED_FLAG, SURVEYOR_REF FROM QNM.BROKER_RECONCILIATION WHERE SURVEYOR_REF = ?";
        return jdbc.query(sql, MAPPER, surveyorRef);
    }

}
