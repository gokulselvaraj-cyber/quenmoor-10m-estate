/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaOffshoreExposure - generated from the policy administration domain model; maintained by hand since 2012-06-08.
 */
package com.quenmoor.claims.offshore;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that validates emea offshore exposure ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2008-06-19
 */
@Entity
@Table(name = "EMEA_OFFSHORE_EXPOSURE", schema = "QNM")
public class EmeaOffshoreExposure {

    @Id
    @Column(name = "EXPOSURE_NO", length = 12)
    private String exposureNo;

    @Column(name = "OFFSHORE_REF", length = 16)
    private String offshoreRef;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    protected EmeaOffshoreExposure() {
        // required by the persistence provider
    }

    public String getExposureNo() {
        return exposureNo;
    }

    public void setExposureNo(String exposureNo) {
        this.exposureNo = exposureNo;
    }

    public String getOffshoreRef() {
        return offshoreRef;
    }

    public void setOffshoreRef(String offshoreRef) {
        this.offshoreRef = offshoreRef;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    /**
     * Emea offshore exposure recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Emea offshore exposure allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaOffshoreExposureWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
