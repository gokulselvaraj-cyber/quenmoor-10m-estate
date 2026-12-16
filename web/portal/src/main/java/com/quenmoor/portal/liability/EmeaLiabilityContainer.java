/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaLiabilityContainer - generated from the policy administration domain model; maintained by hand since 2009-05-20.
 */
package com.quenmoor.portal.liability;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that allocates emea liability container before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2009-03-14
 */
@Entity
@Table(name = "EMEA_LIABILITY_CONTAINER", schema = "QNM")
public class EmeaLiabilityContainer {

    @Id
    @Column(name = "CONTAINER_NO", length = 12)
    private String containerNo;

    @Column(name = "LIABILITY_REF", length = 16)
    private String liabilityRef;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "REMARKS", length = 120)
    private String remarks;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    protected EmeaLiabilityContainer() {
        // required by the persistence provider
    }

    public String getContainerNo() {
        return containerNo;
    }

    public void setContainerNo(String containerNo) {
        this.containerNo = containerNo;
    }

    public String getLiabilityRef() {
        return liabilityRef;
    }

    public void setLiabilityRef(String liabilityRef) {
        this.liabilityRef = liabilityRef;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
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

    public String getRemarks() {
        return remarks;
    }

    public void setRemarks(String remarks) {
        this.remarks = remarks;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

}
