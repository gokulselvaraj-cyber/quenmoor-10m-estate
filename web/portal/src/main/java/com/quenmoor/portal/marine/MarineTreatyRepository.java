/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineTreatyRepository - generated from the policy administration domain model; maintained by hand since 1996-03-01.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that recalculates marine treaty for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-12-07
 */
@Repository
public class MarineTreatyRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<MarineTreaty> MAPPER = (rs, row) -> {
        MarineTreaty entity = new MarineTreaty();
        entity.setTreatyNo(rs.getString("TREATY_NO"));
        entity.setMarineRef(rs.getString("MARINE_REF"));
        entity.setRemarks(rs.getString("REMARKS"));
        entity.setPriority(rs.getInt("PRIORITY"));
        entity.setNetAmount(rs.getBigDecimal("NET_AMOUNT"));
        entity.setSumInsured(rs.getBigDecimal("SUM_INSURED"));
        return entity;
    };

    public MarineTreatyRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<MarineTreaty> findByTreatyNo(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineTreaty> findBySumInsured(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineTreaty> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findByContactEmail(String contactEmail) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineTreaty> findByVoyageRef(String voyageRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineTreaty> findByMarineRef(String marineRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineTreaty> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineTreaty> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineTreaty> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineTreaty> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineTreaty> findByMarineRef2(String marineRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineTreaty> findByRemarks(String remarks) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineTreaty> findByTreatyNo2(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findByCreatedTs(Instant createdTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineTreaty> findByRemarks2(String remarks) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineTreaty> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<MarineTreaty> findByVoyageRef2(String voyageRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineTreaty> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findByTreatyNo3(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findByContactEmail2(String contactEmail) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineTreaty> findBySumInsured2(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineTreaty> findByContactEmail3(String contactEmail) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE CONTACT_EMAIL = ?";
        return jdbc.query(sql, MAPPER, contactEmail);
    }

    public List<MarineTreaty> findByMarineRef3(String marineRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE MARINE_REF = ?";
        return jdbc.query(sql, MAPPER, marineRef);
    }

    public List<MarineTreaty> findByRemarks3(String remarks) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineTreaty> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineTreaty> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<MarineTreaty> findByVoyageRef3(String voyageRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineTreaty> findByPriority(int priority) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineTreaty> findByTreatyNo4(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findByTreatyNo5(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findByNetAmount(BigDecimal netAmount) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineTreaty> findByNetAmount2(BigDecimal netAmount) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineTreaty> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findByRemarks4(String remarks) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineTreaty> findByPriority2(int priority) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineTreaty> findByRemarks5(String remarks) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE REMARKS = ?";
        return jdbc.query(sql, MAPPER, remarks);
    }

    public List<MarineTreaty> findByNetAmount3(BigDecimal netAmount) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineTreaty> findByPriority3(int priority) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE PRIORITY = ?";
        return jdbc.query(sql, MAPPER, priority);
    }

    public List<MarineTreaty> findByNetAmount4(BigDecimal netAmount) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE NET_AMOUNT = ?";
        return jdbc.query(sql, MAPPER, netAmount);
    }

    public List<MarineTreaty> findBySumInsured3(BigDecimal sumInsured) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SUM_INSURED = ?";
        return jdbc.query(sql, MAPPER, sumInsured);
    }

    public List<MarineTreaty> findByCreatedTs2(Instant createdTs) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE CREATED_TS = ?";
        return jdbc.query(sql, MAPPER, createdTs);
    }

    public List<MarineTreaty> findByTreatyNo6(String treatyNo) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE TREATY_NO = ?";
        return jdbc.query(sql, MAPPER, treatyNo);
    }

    public List<MarineTreaty> findByVoyageRef4(String voyageRef) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE VOYAGE_REF = ?";
        return jdbc.query(sql, MAPPER, voyageRef);
    }

    public List<MarineTreaty> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<MarineTreaty> findBySettlementDate7(LocalDate settlementDate) {
        String sql = "SELECT TREATY_NO, MARINE_REF, REMARKS, PRIORITY, NET_AMOUNT FROM QNM.MARINE_TREATY WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

}
