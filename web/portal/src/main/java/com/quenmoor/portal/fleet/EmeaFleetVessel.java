/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaFleetVessel - generated from the policy administration domain model; maintained by hand since 2009-10-27.
 */
package com.quenmoor.portal.fleet;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reports on emea fleet vessel when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1994-03-09
 */
@Entity
@Table(name = "EMEA_FLEET_VESSEL", schema = "QNM")
public class EmeaFleetVessel {

    @Id
    @Column(name = "VESSEL_NO", length = 12)
    private String vesselNo;

    @Column(name = "FLEET_REF", length = 10)
    private String fleetRef;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "TAX_AMOUNT")
    private BigDecimal taxAmount;

    @Column(name = "PRIORITY")
    private int priority;

    protected EmeaFleetVessel() {
        // required by the persistence provider
    }

    public String getVesselNo() {
        return vesselNo;
    }

    public void setVesselNo(String vesselNo) {
        this.vesselNo = vesselNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public BigDecimal getRatePct() {
        return ratePct;
    }

    public void setRatePct(BigDecimal ratePct) {
        this.ratePct = ratePct;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public BigDecimal getTaxAmount() {
        return taxAmount;
    }

    public void setTaxAmount(BigDecimal taxAmount) {
        this.taxAmount = taxAmount;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    /**
     * Emea fleet vessel loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaFleetVesselWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
