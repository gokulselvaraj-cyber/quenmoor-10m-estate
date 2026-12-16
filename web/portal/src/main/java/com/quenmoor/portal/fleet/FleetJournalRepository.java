/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetJournalRepository - generated from the policy administration domain model; maintained by hand since 2018-01-14.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.jdbc.core.JdbcTemplate;
import org.springframework.jdbc.core.RowMapper;
import org.springframework.stereotype.Repository;

/**
 * Component that allocates fleet journal so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-06-10
 */
@Repository
public class FleetJournalRepository {

    private final JdbcTemplate jdbc;
    private static final RowMapper<FleetJournal> MAPPER = (rs, row) -> {
        FleetJournal entity = new FleetJournal();
        entity.setJournalNo(rs.getString("JOURNAL_NO"));
        entity.setFleetRef(rs.getString("FLEET_REF"));
        entity.setCreatedBy(rs.getString("CREATED_BY"));
        entity.setApprovedFlag(rs.getBoolean("APPROVED_FLAG"));
        entity.setVesselName(rs.getString("VESSEL_NAME"));
        return entity;
    };

    public FleetJournalRepository(JdbcTemplate jdbc) {
        this.jdbc = jdbc;
    }

    public List<FleetJournal> findByEffectiveDate(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetJournal> findBySettlementDate(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByUpdatedTs(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByFleetRef(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByUpdatedTs2(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByCreatedBy(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByTreatyRef(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByUpdatedTs3(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByInsuredName(String insuredName) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetJournal> findByApprovedFlag(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findBySettlementDate2(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByVesselName(String vesselName) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE VESSEL_NAME = ?";
        return jdbc.query(sql, MAPPER, vesselName);
    }

    public List<FleetJournal> findByFleetRef2(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByEffectiveDate2(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetJournal> findByCreatedBy2(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByUpdatedTs4(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByApprovedFlag2(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByJournalNo(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findByEffectiveDate3(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetJournal> findByJournalNo2(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findByApprovedFlag3(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByCreatedBy3(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByInsuredName2(String insuredName) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetJournal> findByPortOfDischarge(String portOfDischarge) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetJournal> findByPortOfDischarge2(String portOfDischarge) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetJournal> findByPortOfDischarge3(String portOfDischarge) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetJournal> findByPortOfDischarge4(String portOfDischarge) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetJournal> findByCreatedBy4(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByTreatyRef2(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByTreatyRef3(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findBySettlementDate3(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByCreatedBy5(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByCreatedBy6(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByTreatyRef4(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByTreatyRef5(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByFleetRef3(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByFleetRef4(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByTreatyRef6(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByFleetRef5(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByTreatyRef7(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findBySettlementDate4(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByUpdatedTs5(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByFleetRef6(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByJournalNo3(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findBySettlementDate5(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByInsuredName3(String insuredName) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE INSURED_NAME = ?";
        return jdbc.query(sql, MAPPER, insuredName);
    }

    public List<FleetJournal> findByFleetRef7(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findByEffectiveDate4(LocalDate effectiveDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE EFFECTIVE_DATE = ?";
        return jdbc.query(sql, MAPPER, effectiveDate);
    }

    public List<FleetJournal> findByTreatyRef8(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByJournalNo4(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findByJournalNo5(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findByApprovedFlag4(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByUpdatedTs6(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByJournalNo6(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

    public List<FleetJournal> findByTreatyRef9(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByUpdatedTs7(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByFleetRef8(String fleetRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE FLEET_REF = ?";
        return jdbc.query(sql, MAPPER, fleetRef);
    }

    public List<FleetJournal> findBySettlementDate6(LocalDate settlementDate) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE SETTLEMENT_DATE = ?";
        return jdbc.query(sql, MAPPER, settlementDate);
    }

    public List<FleetJournal> findByApprovedFlag5(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByApprovedFlag6(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByTreatyRef10(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByUpdatedTs8(Instant updatedTs) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE UPDATED_TS = ?";
        return jdbc.query(sql, MAPPER, updatedTs);
    }

    public List<FleetJournal> findByApprovedFlag7(boolean approvedFlag) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE APPROVED_FLAG = ?";
        return jdbc.query(sql, MAPPER, approvedFlag);
    }

    public List<FleetJournal> findByCreatedBy7(String createdBy) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE CREATED_BY = ?";
        return jdbc.query(sql, MAPPER, createdBy);
    }

    public List<FleetJournal> findByPortOfDischarge5(String portOfDischarge) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE PORT_OF_DISCHARGE = ?";
        return jdbc.query(sql, MAPPER, portOfDischarge);
    }

    public List<FleetJournal> findByTreatyRef11(String treatyRef) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE TREATY_REF = ?";
        return jdbc.query(sql, MAPPER, treatyRef);
    }

    public List<FleetJournal> findByJournalNo7(String journalNo) {
        String sql = "SELECT JOURNAL_NO, FLEET_REF, CREATED_BY, APPROVED_FLAG, EFFECTIVE_DATE FROM QNM.FLEET_JOURNAL WHERE JOURNAL_NO = ?";
        return jdbc.query(sql, MAPPER, journalNo);
    }

}
