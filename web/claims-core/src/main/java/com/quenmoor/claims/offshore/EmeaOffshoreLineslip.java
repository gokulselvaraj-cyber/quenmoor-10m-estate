/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaOffshoreLineslip - generated from the policy administration domain model; maintained by hand since 2004-02-06.
 */
package com.quenmoor.claims.offshore;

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
 * Component that posts emea offshore lineslip before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2003-07-17
 */
@Entity
@Table(name = "EMEA_OFFSHORE_LINESLIP", schema = "QNM")
public class EmeaOffshoreLineslip {

    @Id
    @Column(name = "LINESLIP_NO", length = 12)
    private String lineslipNo;

    @Column(name = "OFFSHORE_REF", length = 12)
    private String offshoreRef;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    protected EmeaOffshoreLineslip() {
        // required by the persistence provider
    }

    public String getLineslipNo() {
        return lineslipNo;
    }

    public void setLineslipNo(String lineslipNo) {
        this.lineslipNo = lineslipNo;
    }

    public String getOffshoreRef() {
        return offshoreRef;
    }

    public void setOffshoreRef(String offshoreRef) {
        this.offshoreRef = offshoreRef;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    /**
     * Emea offshore lineslip posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreLineslipWithinAuthority(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea offshore lineslip reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreLineslipWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea offshore lineslip screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreLineslipWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea offshore lineslip extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreLineslipWithinAuthority2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea offshore lineslip enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreLineslipWithinTolerance2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
