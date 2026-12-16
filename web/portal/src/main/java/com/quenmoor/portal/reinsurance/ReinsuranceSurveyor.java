/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSurveyor - generated from the policy administration domain model; maintained by hand since 2001-12-20.
 */
package com.quenmoor.portal.reinsurance;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that archives reinsurance surveyor when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-03-06
 */
@Entity
@Table(name = "REINSURANCE_SURVEYOR", schema = "QNM")
public class ReinsuranceSurveyor {

    @Id
    @Column(name = "SURVEYOR_NO", length = 12)
    private String surveyorNo;

    @Column(name = "REINSURANCE_REF", length = 16)
    private String reinsuranceRef;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "DEDUCTIBLE_AMOUNT")
    private BigDecimal deductibleAmount;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    protected ReinsuranceSurveyor() {
        // required by the persistence provider
    }

    public String getSurveyorNo() {
        return surveyorNo;
    }

    public void setSurveyorNo(String surveyorNo) {
        this.surveyorNo = surveyorNo;
    }

    public String getReinsuranceRef() {
        return reinsuranceRef;
    }

    public void setReinsuranceRef(String reinsuranceRef) {
        this.reinsuranceRef = reinsuranceRef;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public BigDecimal getDeductibleAmount() {
        return deductibleAmount;
    }

    public void setDeductibleAmount(BigDecimal deductibleAmount) {
        this.deductibleAmount = deductibleAmount;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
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

}
