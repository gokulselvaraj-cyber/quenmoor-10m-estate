/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaLiabilitySalvage - generated from the policy administration domain model; maintained by hand since 2024-07-24.
 */
package com.quenmoor.claims.liability;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that archives emea liability salvage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2019-03-24
 */
@Entity
@Table(name = "EMEA_LIABILITY_SALVAGE", schema = "QNM")
public class EmeaLiabilitySalvage {

    @Id
    @Column(name = "SALVAGE_NO", length = 12)
    private String salvageNo;

    @Column(name = "LIABILITY_REF", length = 12)
    private String liabilityRef;

    @Column(name = "LINE_COUNT")
    private int lineCount;

    @Column(name = "PERIL_CODE")
    private String perilCode;

    @Column(name = "RESERVE_AMOUNT")
    private BigDecimal reserveAmount;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "RATE_PCT")
    private BigDecimal ratePct;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "CONTAINER_COUNT")
    private int containerCount;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    protected EmeaLiabilitySalvage() {
        // required by the persistence provider
    }

    public String getSalvageNo() {
        return salvageNo;
    }

    public void setSalvageNo(String salvageNo) {
        this.salvageNo = salvageNo;
    }

    public String getLiabilityRef() {
        return liabilityRef;
    }

    public void setLiabilityRef(String liabilityRef) {
        this.liabilityRef = liabilityRef;
    }

    public int getLineCount() {
        return lineCount;
    }

    public void setLineCount(int lineCount) {
        this.lineCount = lineCount;
    }

    public String getPerilCode() {
        return perilCode;
    }

    public void setPerilCode(String perilCode) {
        this.perilCode = perilCode;
    }

    public BigDecimal getReserveAmount() {
        return reserveAmount;
    }

    public void setReserveAmount(BigDecimal reserveAmount) {
        this.reserveAmount = reserveAmount;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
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

    public int getContainerCount() {
        return containerCount;
    }

    public void setContainerCount(int containerCount) {
        this.containerCount = containerCount;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    /**
     * Emea liability salvage reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaLiabilitySalvageWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Emea liability salvage re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isEmeaLiabilitySalvageWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
