/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerContainer - generated from the policy administration domain model; maintained by hand since 1995-09-13.
 */
package com.quenmoor.portal.broker;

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
 * Component that loads broker container when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-11-09
 */
@Entity
@Table(name = "BROKER_CONTAINER", schema = "QNM")
public class BrokerContainer {

    @Id
    @Column(name = "CONTAINER_NO", length = 12)
    private String containerNo;

    @Column(name = "BROKER_REF", length = 10)
    private String brokerRef;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "EXPIRY_DATE")
    private LocalDate expiryDate;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "PRIORITY")
    private int priority;

    protected BrokerContainer() {
        // required by the persistence provider
    }

    public String getContainerNo() {
        return containerNo;
    }

    public void setContainerNo(String containerNo) {
        this.containerNo = containerNo;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public BigDecimal getRatePct() {
        return ratePct;
    }

    public void setRatePct(BigDecimal ratePct) {
        this.ratePct = ratePct;
    }

    public LocalDate getExpiryDate() {
        return expiryDate;
    }

    public void setExpiryDate(LocalDate expiryDate) {
        this.expiryDate = expiryDate;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

}
