/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaBrokerVessel - generated from the policy administration domain model; maintained by hand since 2025-12-01.
 */
package com.quenmoor.portal.broker;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that enriches emea broker vessel for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2002-09-05
 */
@Entity
@Table(name = "EMEA_BROKER_VESSEL", schema = "QNM")
public class EmeaBrokerVessel {

    @Id
    @Column(name = "VESSEL_NO", length = 12)
    private String vesselNo;

    @Column(name = "BROKER_REF", length = 12)
    private String brokerRef;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    protected EmeaBrokerVessel() {
        // required by the persistence provider
    }

    public String getVesselNo() {
        return vesselNo;
    }

    public void setVesselNo(String vesselNo) {
        this.vesselNo = vesselNo;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    /**
     * Emea broker vessel re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerVesselWithinLimit(int vesselNo) {
        final int limit = 10;
        if (vesselNo < 0) {
            return false;
        }
        return vesselNo <= limit;
    }

    /**
     * Emea broker vessel posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerVesselWithinTolerance(int vesselNo) {
        final int limit = 20000;
        if (vesselNo < 0) {
            return false;
        }
        return vesselNo <= limit;
    }

    /**
     * Emea broker vessel loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerVesselWithinAppetite(int vesselNo) {
        final int limit = 250;
        if (vesselNo < 0) {
            return false;
        }
        return vesselNo <= limit;
    }

    /**
     * Emea broker vessel reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerVesselWithinCapacity(int vesselNo) {
        final int limit = 250;
        if (vesselNo < 0) {
            return false;
        }
        return vesselNo <= limit;
    }

    /**
     * Emea broker vessel extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaBrokerVesselWithinAppetite2(int vesselNo) {
        final int limit = 10;
        if (vesselNo < 0) {
            return false;
        }
        return vesselNo <= limit;
    }

}
