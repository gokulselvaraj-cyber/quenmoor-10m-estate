/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCertificate - generated from the policy administration domain model; maintained by hand since 2025-01-28.
 */
package com.quenmoor.portal.fleet;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that reports on fleet certificate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2010-12-16
 */
@Entity
@Table(name = "FLEET_CERTIFICATE", schema = "QNM")
public class FleetCertificate {

    @Id
    @Column(name = "CERTIFICATE_NO", length = 12)
    private String certificateNo;

    @Column(name = "FLEET_REF", length = 16)
    private String fleetRef;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "UPDATED_TS")
    private Instant updatedTs;

    @Column(name = "INSURED_NAME", length = 60)
    private String insuredName;

    @Column(name = "CONTACT_EMAIL", length = 80)
    private String contactEmail;

    @Column(name = "CURRENCY_CODE")
    private String currencyCode;

    protected FleetCertificate() {
        // required by the persistence provider
    }

    public String getCertificateNo() {
        return certificateNo;
    }

    public void setCertificateNo(String certificateNo) {
        this.certificateNo = certificateNo;
    }

    public String getFleetRef() {
        return fleetRef;
    }

    public void setFleetRef(String fleetRef) {
        this.fleetRef = fleetRef;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public Instant getUpdatedTs() {
        return updatedTs;
    }

    public void setUpdatedTs(Instant updatedTs) {
        this.updatedTs = updatedTs;
    }

    public String getInsuredName() {
        return insuredName;
    }

    public void setInsuredName(String insuredName) {
        this.insuredName = insuredName;
    }

    public String getContactEmail() {
        return contactEmail;
    }

    public void setContactEmail(String contactEmail) {
        this.contactEmail = contactEmail;
    }

    public String getCurrencyCode() {
        return currencyCode;
    }

    public void setCurrencyCode(String currencyCode) {
        this.currencyCode = currencyCode;
    }

}
