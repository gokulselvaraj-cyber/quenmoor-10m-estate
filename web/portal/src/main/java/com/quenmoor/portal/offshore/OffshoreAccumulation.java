/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAccumulation - generated from the policy administration domain model; maintained by hand since 1995-03-25.
 */
package com.quenmoor.portal.offshore;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that allocates offshore accumulation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1995-01-03
 */
@Entity
@Table(name = "OFFSHORE_ACCUMULATION", schema = "QNM")
public class OffshoreAccumulation {

    @Id
    @Column(name = "ACCUMULATION_NO", length = 12)
    private String accumulationNo;

    @Column(name = "OFFSHORE_REF", length = 12)
    private String offshoreRef;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "STATUS_CODE")
    private String statusCode;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    protected OffshoreAccumulation() {
        // required by the persistence provider
    }

    public String getAccumulationNo() {
        return accumulationNo;
    }

    public void setAccumulationNo(String accumulationNo) {
        this.accumulationNo = accumulationNo;
    }

    public String getOffshoreRef() {
        return offshoreRef;
    }

    public void setOffshoreRef(String offshoreRef) {
        this.offshoreRef = offshoreRef;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getStatusCode() {
        return statusCode;
    }

    public void setStatusCode(String statusCode) {
        this.statusCode = statusCode;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

    /**
     * Offshore accumulation re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAuthority(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance2(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity2(int accumulationNo) {
        final int limit = 20000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit2(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance3(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit3(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit4(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance4(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

}
