/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaMarineReferral - generated from the policy administration domain model; maintained by hand since 2009-08-11.
 */
package com.quenmoor.portal.marine;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that recalculates emea marine referral for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-10-02
 */
@Entity
@Table(name = "EMEA_MARINE_REFERRAL", schema = "QNM")
public class EmeaMarineReferral {

    @Id
    @Column(name = "REFERRAL_NO", length = 12)
    private String referralNo;

    @Column(name = "MARINE_REF", length = 10)
    private String marineRef;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    protected EmeaMarineReferral() {
        // required by the persistence provider
    }

    public String getReferralNo() {
        return referralNo;
    }

    public void setReferralNo(String referralNo) {
        this.referralNo = referralNo;
    }

    public String getMarineRef() {
        return marineRef;
    }

    public void setMarineRef(String marineRef) {
        this.marineRef = marineRef;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    /**
     * Emea marine referral screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineReferralWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea marine referral archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineReferralWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea marine referral allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineReferralWithinAppetite(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea marine referral archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineReferralWithinTolerance2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Emea marine referral flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaMarineReferralWithinAppetite2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
