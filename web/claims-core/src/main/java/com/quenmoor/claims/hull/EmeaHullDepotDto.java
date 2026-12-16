/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaHullDepotDto - generated from the policy administration domain model; maintained by hand since 2016-09-15.
 */
package com.quenmoor.claims.hull;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that validates emea hull depot for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-05-02
 */
public class EmeaHullDepotDto {

    private String depotNo;
    private String hullRef;
    private boolean cancelledFlag;
    private String portOfDischarge;
    private String countryCode;
    private Instant createdTs;
    private LocalDate effectiveDate;
    private String remarks;
    private String currencyCode;

    public String getDepotNo() { return depotNo; }
    public void setDepotNo(String v) { this.depotNo = v; }

    public String getHullRef() { return hullRef; }
    public void setHullRef(String v) { this.hullRef = v; }

    public boolean getCancelledFlag() { return cancelledFlag; }
    public void setCancelledFlag(boolean v) { this.cancelledFlag = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public Instant getCreatedTs() { return createdTs; }
    public void setCreatedTs(Instant v) { this.createdTs = v; }

    public LocalDate getEffectiveDate() { return effectiveDate; }
    public void setEffectiveDate(LocalDate v) { this.effectiveDate = v; }

    public String getRemarks() { return remarks; }
    public void setRemarks(String v) { this.remarks = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    /**
     * Emea hull depot recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinCapacity(int depotNo) {
        final int limit = 10;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite2(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinCapacity2(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinCapacity3(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAuthority(int depotNo) {
        final int limit = 50;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite3(int depotNo) {
        final int limit = 250;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance2(int depotNo) {
        final int limit = 50;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance3(int depotNo) {
        final int limit = 1000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite4(int depotNo) {
        final int limit = 10;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance4(int depotNo) {
        final int limit = 50;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite5(int depotNo) {
        final int limit = 250;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAppetite6(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinCapacity4(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

}
