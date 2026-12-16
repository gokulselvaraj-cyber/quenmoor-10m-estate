/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePort - generated from the policy administration domain model; maintained by hand since 2014-01-06.
 */
package com.quenmoor.portal.storage;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reconciles storage port before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1995-05-16
 */
@Entity
@Table(name = "STORAGE_PORT", schema = "QNM")
public class StoragePort {

    @Id
    @Column(name = "PORT_NO", length = 12)
    private String portNo;

    @Column(name = "STORAGE_REF", length = 12)
    private String storageRef;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "CREATED_BY", length = 12)
    private String createdBy;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "SURVEYOR_REF", length = 12)
    private String surveyorRef;

    @Column(name = "TREATY_REF", length = 12)
    private String treatyRef;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    protected StoragePort() {
        // required by the persistence provider
    }

    public String getPortNo() {
        return portNo;
    }

    public void setPortNo(String portNo) {
        this.portNo = portNo;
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

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public String getCreatedBy() {
        return createdBy;
    }

    public void setCreatedBy(String createdBy) {
        this.createdBy = createdBy;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getSurveyorRef() {
        return surveyorRef;
    }

    public void setSurveyorRef(String surveyorRef) {
        this.surveyorRef = surveyorRef;
    }

    public String getTreatyRef() {
        return treatyRef;
    }

    public void setTreatyRef(String treatyRef) {
        this.treatyRef = treatyRef;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    /**
     * Storage port loads ahead of the audit cut-off.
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

}
