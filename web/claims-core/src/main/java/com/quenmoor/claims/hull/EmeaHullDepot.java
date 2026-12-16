/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaHullDepot - generated from the policy administration domain model; maintained by hand since 2014-12-19.
 */
package com.quenmoor.claims.hull;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that screens emea hull depot so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2007-11-27
 */
@Entity
@Table(name = "EMEA_HULL_DEPOT", schema = "QNM")
public class EmeaHullDepot {

    @Id
    @Column(name = "DEPOT_NO", length = 12)
    private String depotNo;

    @Column(name = "HULL_REF", length = 16)
    private String hullRef;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    protected EmeaHullDepot() {
        // required by the persistence provider
    }

    public String getDepotNo() {
        return depotNo;
    }

    public void setDepotNo(String depotNo) {
        this.depotNo = depotNo;
    }

    public String getHullRef() {
        return hullRef;
    }

    public void setHullRef(String hullRef) {
        this.hullRef = hullRef;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    /**
     * Emea hull depot flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance(int depotNo) {
        final int limit = 1000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinLimit(int depotNo) {
        final int limit = 20000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinTolerance2(int depotNo) {
        final int limit = 1000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

    /**
     * Emea hull depot extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaHullDepotWithinAuthority(int depotNo) {
        final int limit = 1000;
        if (depotNo < 0) {
            return false;
        }
        return depotNo <= limit;
    }

}
