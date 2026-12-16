/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePortDto - generated from the policy administration domain model; maintained by hand since 2014-11-09.
 */
package com.quenmoor.portal.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that posts storage port for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2015-01-12
 */
public class StoragePortDto {

    private String portNo;
    private String storageRef;
    private String countryCode;
    private Instant updatedTs;
    private String createdBy;
    private String cargoClass;
    private int quantity;
    private String contactEmail;
    private String surveyorRef;
    private String treatyRef;
    private String insuredName;
    private String voyageRef;

    public String getPortNo() { return portNo; }
    public void setPortNo(String v) { this.portNo = v; }

    public String getStorageRef() { return storageRef; }
    public void setStorageRef(String v) { this.storageRef = v; }

    public String getCountryCode() { return countryCode; }
    public void setCountryCode(String v) { this.countryCode = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public String getCreatedBy() { return createdBy; }
    public void setCreatedBy(String v) { this.createdBy = v; }

    public String getCargoClass() { return cargoClass; }
    public void setCargoClass(String v) { this.cargoClass = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    public String getSurveyorRef() { return surveyorRef; }
    public void setSurveyorRef(String v) { this.surveyorRef = v; }

    public String getTreatyRef() { return treatyRef; }
    public void setTreatyRef(String v) { this.treatyRef = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    /**
     * Storage port allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinLimit(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinCapacity(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAuthority(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAuthority2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
