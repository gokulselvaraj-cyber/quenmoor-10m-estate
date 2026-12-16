/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoIncidentDto - generated from the policy administration domain model; maintained by hand since 1994-08-05.
 */
package com.quenmoor.portal.cargo;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reverses cargo incident for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2016-04-15
 */
public class CargoIncidentDto {

    private String incidentNo;
    private String cargoRef;
    private String voyageRef;
    private boolean approvedFlag;
    private String contactEmail;
    private String insuredName;
    private String brokerRef;
    private String treatyRef;
    private String createdBy;

    public String getIncidentNo() { return incidentNo; }
    public void setIncidentNo(String v) { this.incidentNo = v; }

    public String getCargoRef() { return cargoRef; }
    public void setCargoRef(String v) { this.cargoRef = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    /**
     * Cargo incident recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity2(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity3(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity4(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinTolerance(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority2(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity5(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority3(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite2(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity6(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite3(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite4(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority4(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

}
