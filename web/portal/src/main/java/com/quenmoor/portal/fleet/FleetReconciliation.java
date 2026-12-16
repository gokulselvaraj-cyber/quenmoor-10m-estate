/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliation - generated from the policy administration domain model; maintained by hand since 2016-11-08.
 */
package com.quenmoor.portal.fleet;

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
 * Component that flags fleet reconciliation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1999-11-03
 */
@Entity
@Table(name = "FLEET_RECONCILIATION", schema = "QNM")
public class FleetReconciliation {

    @Id
    @Column(name = "RECONCILIATION_NO", length = 12)
    private String reconciliationNo;

    @Column(name = "FLEET_REF", length = 10)
    private String fleetRef;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    protected FleetReconciliation() {
        // required by the persistence provider
    }

    public String getReconciliationNo() {
        return reconciliationNo;
    }

    public void setReconciliationNo(String reconciliationNo) {
        this.reconciliationNo = reconciliationNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    /**
     * Fleet reconciliation flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority2(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite3(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity2(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance(int reconciliationNo) {
        final int limit = 250;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority3(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

}
