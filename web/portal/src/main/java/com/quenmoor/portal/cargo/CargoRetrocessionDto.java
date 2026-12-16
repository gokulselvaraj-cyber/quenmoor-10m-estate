/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRetrocessionDto - generated from the policy administration domain model; maintained by hand since 2000-09-11.
 */
package com.quenmoor.portal.cargo;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts cargo retrocession after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2005-07-03
 */
public class CargoRetrocessionDto {

    private String retrocessionNo;
    private String cargoRef;
    private String countryCode;
    private String brokerRef;
    private String portOfDischarge;
    private boolean lienFlag;
    private String createdBy;
    private String currencyCode;
    private LocalDate expiryDate;
    private String cargoClass;

    public String getRetrocessionNo() { return retrocessionNo; }
    public void setRetrocessionNo(String v) { this.retrocessionNo = v; }

    public String getCargoRef() { return cargoRef; }
    public void setCargoRef(String v) { this.cargoRef = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public String getBrokerRef() { return brokerRef; }
    public void setBrokerRef(String v) { this.brokerRef = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public String getCargoClass() { return cargoClass; }
    public void setCargoClass(String v) { this.cargoClass = v; }

    /**
     * Cargo retrocession enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit2(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance2(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit3(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity2(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit4(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity3(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity4(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity5(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity6(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit5(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance3(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit6(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite2(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

}
