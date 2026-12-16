/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSettlementRepository - generated from the policy administration domain model; maintained by hand since 2022-03-11.
 */
package com.quenmoor.claims.inland;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that approves inland settlement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-08-26
 */
@Repository
public class InlandSettlementRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<InlandSettlement> MAPPER = (rs, row) -> {
        InlandSettlement entity = new InlandSettlement();
        entity.setSettlementNo(rs.getString("SETTLEMENT_NO"));
        entity.setInlandRef(rs.getString("INLAND_REF"));
        entity.setCancelledFlag(rs.getBoolean("CANCELLED_FLAG"));
        entity.setLienFlag(rs.getBoolean("LIEN_FLAG"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        return entity;
    };

    public InlandSettlementRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<InlandSettlement> findByContainerCount(int containerCount) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandSettlement> findByLienFlag(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSettlement> findByCancelledFlag(boolean cancelledFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSettlement> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<InlandSettlement> findBySettlementNo(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<InlandSettlement> findByContainerCount2(int containerCount) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

    public List<InlandSettlement> findByCancelledFlag2(boolean cancelledFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSettlement> findByBrokerRef(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSettlement> findByVoyageRef(String voyageRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<InlandSettlement> findByBrokerRef2(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSettlement> findBySettlementNo2(String settlementNo) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE SETTLEMENT_NO = ?";
        return jdbc.query(sql, MAPPER, settlementNo);
    }

    public List<InlandSettlement> findByCancelledFlag3(boolean cancelledFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSettlement> findByInlandRef(String inlandRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE INLAND_REF = ?";
        return jdbc.query(sql, MAPPER, inlandRef);
    }

    public List<InlandSettlement> findByLienFlag2(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSettlement> findByLienFlag3(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSettlement> findByBrokerRef3(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSettlement> findByPriority(int priority) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<InlandSettlement> findByCancelledFlag4(boolean cancelledFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSettlement> findByBrokerRef4(String brokerRef) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE BROKER_REF = ?";
        return jdbc.query(sql, MAPPER, brokerRef);
    }

    public List<InlandSettlement> findByLienFlag4(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSettlement> findByLienFlag5(boolean lienFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE LIEN_FLAG = ?";
        return jdbc.query(sql, MAPPER, lienFlag);
    }

    public List<InlandSettlement> findByCancelledFlag5(boolean cancelledFlag) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CANCELLED_FLAG = ?";
        return jdbc.query(sql, MAPPER, cancelledFlag);
    }

    public List<InlandSettlement> findByContainerCount3(int containerCount) {
        String sql = "SELECT SETTLEMENT_NO, INLAND_REF, CANCELLED_FLAG, LIEN_FLAG, EFFECTIVE_DATE FROM QNM.INLAND_SETTLEMENT WHERE CONTAINER_COUNT = ?";
        return jdbc.query(sql, MAPPER, containerCount);
    }

}
