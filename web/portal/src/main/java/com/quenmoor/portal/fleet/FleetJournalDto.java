/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetJournalDto - generated from the policy administration domain model; maintained by hand since 2020-06-21.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that approves fleet journal for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2019-11-18
 */
public class FleetJournalDto {

    private String journalNo;
    private String fleetRef;
    private String createdBy;
    private boolean approvedFlag;
    private LocalDate effectiveDate;
    private String vesselName;
    private String portOfDischarge;
    private String treatyRef;
    private LocalDate settlementDate;
    private Instant updatedTs;
    private String insuredName;

    public String getJournalNo() { return journalNo; }
    public void setJournalNo(String v) { this.journalNo = v; }

    public String getFleetRef() { return fleetRef; }
    public void setFleetRef(String v) { this.fleetRef = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public String getVesselName() { return vesselName; }
    public void setVesselName(String v) { this.vesselName = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public LocalDate getSettlementDate() { return settlementDate; }
    public void setSettlementDate(LocalDate v) { this.settlementDate = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    /**
     * Fleet journal flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance2(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite2(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity2(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority2(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority3(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance3(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite3(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

}
