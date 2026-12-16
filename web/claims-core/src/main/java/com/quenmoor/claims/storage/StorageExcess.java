/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageExcess - generated from the policy administration domain model; maintained by hand since 2006-02-25.
 */
package com.quenmoor.claims.storage;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that archives storage excess when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2007-11-19
 */
@Entity
@Table(name = "STORAGE_EXCESS", schema = "QNM")
public class StorageExcess {

    @Id
    @Column(name = "EXCESS_NO", length = 12)
    private String excessNo;

    @Column(name = "STORAGE_REF", length = 16)
    private String storageRef;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "SETTLEMENT_DATE")
    private LocalDate settlementDate;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    protected StorageExcess() {
        // required by the persistence provider
    }

    public String getExcessNo() {
        return excessNo;
    }

    public void setExcessNo(String excessNo) {
        this.excessNo = excessNo;
    }

    public String getStorageRef() {
        return storageRef;
    }

    public void setStorageRef(String storageRef) {
        this.storageRef = storageRef;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public LocalDate getSettlementDate() {
        return settlementDate;
    }

    public void setSettlementDate(LocalDate settlementDate) {
        this.settlementDate = settlementDate;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    /**
     * Storage excess reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExcessWithinAppetite(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
