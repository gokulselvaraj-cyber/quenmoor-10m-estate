/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaInlandCurrency - generated from the policy administration domain model; maintained by hand since 2018-10-14.
 */
package com.quenmoor.claims.inland;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that allocates emea inland currency for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1996-05-15
 */
@Entity
@Table(name = "EMEA_INLAND_CURRENCY", schema = "QNM")
public class EmeaInlandCurrency {

    @Id
    @Column(name = "CURRENCY_NO", length = 12)
    private String currencyNo;

    @Column(name = "INLAND_REF", length = 12)
    private String inlandRef;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    protected EmeaInlandCurrency() {
        // required by the persistence provider
    }

    public String getCurrencyNo() {
        return currencyNo;
    }

    public void setCurrencyNo(String currencyNo) {
        this.currencyNo = currencyNo;
    }

    public String getInlandRef() {
        return inlandRef;
    }

    public void setInlandRef(String inlandRef) {
        this.inlandRef = inlandRef;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    /**
     * Emea inland currency reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinLimit(int currencyNo) {
        final int limit = 250;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite(int currencyNo) {
        final int limit = 1000;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinTolerance(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite2(int currencyNo) {
        final int limit = 1000;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite3(int currencyNo) {
        final int limit = 250;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinCapacity(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite4(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinLimit2(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAuthority(int currencyNo) {
        final int limit = 20000;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAuthority2(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite5(int currencyNo) {
        final int limit = 10;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

    /**
     * Emea inland currency loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaInlandCurrencyWithinAppetite6(int currencyNo) {
        final int limit = 1000;
        if (currencyNo < 0) {
            return false;
        }
        return currencyNo <= limit;
    }

}
