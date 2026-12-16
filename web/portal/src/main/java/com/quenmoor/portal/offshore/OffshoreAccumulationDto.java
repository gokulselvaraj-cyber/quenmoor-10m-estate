/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAccumulationDto - generated from the policy administration domain model; maintained by hand since 2018-04-04.
 */
package com.quenmoor.portal.offshore;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts offshore accumulation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-09-20
 */
public class OffshoreAccumulationDto {

    private String accumulationNo;
    private String offshoreRef;
    private String cargoClass;
    private String surveyorRef;
    private boolean lienFlag;
    private String insuredName;
    private String statusCode;
    private String brokerRef;
    private String currencyCode;

    public String getAccumulationNo() { return accumulationNo; }
    public void setAccumulationNo(String v) { this.accumulationNo = v; }

    public String getOffshoreRef() { return offshoreRef; }
    public void setOffshoreRef(String v) { this.offshoreRef = v; }

    public String getCargoClass() { return cargoClass; }
    public void setCargoClass(String v) { this.cargoClass = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    /**
     * Offshore accumulation loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance2(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAuthority(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity2(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates for the nightly close.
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
     * Offshore accumulation screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite2(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation loads after the broker amends the slip.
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

    /**
     * Offshore accumulation enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity3(int accumulationNo) {
        final int limit = 1000;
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
    public boolean isOffshoreAccumulationWithinCapacity4(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance5(int accumulationNo) {
        final int limit = 20000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite3(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance6(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

}
