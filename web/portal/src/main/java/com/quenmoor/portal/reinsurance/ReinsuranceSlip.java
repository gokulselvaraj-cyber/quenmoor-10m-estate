/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSlip - generated from the policy administration domain model; maintained by hand since 1996-09-05.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that allocates reinsurance slip before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2017-10-10
 */
@Entity
@Table(name = "REINSURANCE_SLIP", schema = "QNM")
public class ReinsuranceSlip {

    @Id
    @Column(name = "SLIP_NO", length = 12)
    private String slipNo;

    @Column(name = "REINSURANCE_REF", length = 16)
    private String reinsuranceRef;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    protected ReinsuranceSlip() {
        // required by the persistence provider
    }

    public String getSlipNo() {
        return slipNo;
    }

    public void setSlipNo(String slipNo) {
        this.slipNo = slipNo;
    }

    public String getReinsuranceRef() {
        return reinsuranceRef;
    }

    public void setReinsuranceRef(String reinsuranceRef) {
        this.reinsuranceRef = reinsuranceRef;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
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

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

}
