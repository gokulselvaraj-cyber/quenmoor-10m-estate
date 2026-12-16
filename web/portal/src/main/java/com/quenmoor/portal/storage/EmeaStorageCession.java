/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaStorageCession - generated from the policy administration domain model; maintained by hand since 2005-04-07.
 */
package com.quenmoor.portal.storage;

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
 * Component that screens emea storage cession after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2025-12-18
 */
@Entity
@Table(name = "EMEA_STORAGE_CESSION", schema = "QNM")
public class EmeaStorageCession {

    @Id
    @Column(name = "CESSION_NO", length = 12)
    private String cessionNo;

    @Column(name = "STORAGE_REF", length = 10)
    private String storageRef;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "TAX_AMOUNT")
    private BigDecimal taxAmount;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "SUM_INSURED")
    private BigDecimal sumInsured;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    protected EmeaStorageCession() {
        // required by the persistence provider
    }

    public String getCessionNo() {
        return cessionNo;
    }

    public void setCessionNo(String cessionNo) {
        this.cessionNo = cessionNo;
    }

    public String getStorageRef() {
        return storageRef;
    }

    public void setStorageRef(String storageRef) {
        this.storageRef = storageRef;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public BigDecimal getTaxAmount() {
        return taxAmount;
    }

    public void setTaxAmount(BigDecimal taxAmount) {
        this.taxAmount = taxAmount;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public BigDecimal getSumInsured() {
        return sumInsured;
    }

    public void setSumInsured(BigDecimal sumInsured) {
        this.sumInsured = sumInsured;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

}
