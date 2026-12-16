/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaLiabilityPort - generated from the policy administration domain model; maintained by hand since 2001-11-14.
 */
package com.quenmoor.portal.liability;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that validates emea liability port when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2021-06-16
 */
@Entity
@Table(name = "EMEA_LIABILITY_PORT", schema = "QNM")
public class EmeaLiabilityPort {

    @Id
    @Column(name = "PORT_NO", length = 12)
    private String portNo;

    @Column(name = "LIABILITY_REF", length = 10)
    private String liabilityRef;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "APPROVED_FLAG")
    private boolean approvedFlag;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    protected EmeaLiabilityPort() {
        // required by the persistence provider
    }

    public String getPortNo() {
        return portNo;
    }

    public void setPortNo(String portNo) {
        this.portNo = portNo;
    }

    public String getLiabilityRef() {
        return liabilityRef;
    }

    public void setLiabilityRef(String liabilityRef) {
        this.liabilityRef = liabilityRef;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public boolean getApprovedFlag() {
        return approvedFlag;
    }

    public void setApprovedFlag(boolean approvedFlag) {
        this.approvedFlag = approvedFlag;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

}
