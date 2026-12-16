/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageReconciliation - generated from the policy administration domain model; maintained by hand since 2019-06-07.
 */
package com.quenmoor.portal.storage;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that flags storage reconciliation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2006-04-21
 */
@Entity
@Table(name = "STORAGE_RECONCILIATION", schema = "QNM")
public class StorageReconciliation {

    @Id
    @Column(name = "RECONCILIATION_NO", length = 12)
    private String reconciliationNo;

    @Column(name = "STORAGE_REF", length = 12)
    private String storageRef;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "EFFECTIVE_DATE")
    private LocalDate effectiveDate;

    @Column(name = "GROSS_WEIGHT_KG")
    private BigDecimal grossWeightKg;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    protected StorageReconciliation() {
        // required by the persistence provider
    }

    public String getReconciliationNo() {
        return reconciliationNo;
    }

    public void setReconciliationNo(String reconciliationNo) {
        this.reconciliationNo = reconciliationNo;
    }

    public String getStorageRef() {
        return storageRef;
    }

    public void setStorageRef(String storageRef) {
        this.storageRef = storageRef;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public LocalDate getEffectiveDate() {
        return effectiveDate;
    }

    public void setEffectiveDate(LocalDate effectiveDate) {
        this.effectiveDate = effectiveDate;
    }

    public BigDecimal getGrossWeightKg() {
        return grossWeightKg;
    }

    public void setGrossWeightKg(BigDecimal grossWeightKg) {
        this.grossWeightKg = grossWeightKg;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

}
