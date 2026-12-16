/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCertificateDto - generated from the policy administration domain model; maintained by hand since 1997-06-19.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that validates hull certificate ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2001-10-10
 */
public class HullCertificateDto {

    private String certificateNo;
    private String hullRef;
    private int containerCount;
    private LocalDate expiryDate;
    private BigDecimal reserveAmount;
    private int priority;
    private Instant updatedTs;
    private boolean lienFlag;
    private String vesselName;
    private String portOfLoading;
    private int lineCount;
    private String currencyCode;

    public String getCertificateNo() { return certificateNo; }
    public void setCertificateNo(String v) { this.certificateNo = v; }

    public String getHullRef() { return hullRef; }
    public void setHullRef(String v) { this.hullRef = v; }

    public int getContainerCount() { return containerCount; }
    public void setContainerCount(int v) { this.containerCount = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public BigDecimal getReserveAmount() { return reserveAmount; }
    public void setReserveAmount(BigDecimal v) { this.reserveAmount = v; }

    public int getPriority() { return priority; }
    public void setPriority(int v) { this.priority = v; }

    public Instant getUpdatedTs() { return updatedTs; }
    public void setUpdatedTs(Instant v) { this.updatedTs = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getVesselName() { return vesselName; }
    public void setVesselName(String v) { this.vesselName = v; }

    public String getPortOfLoading() { return portOfLoading; }
    public void setPortOfLoading(String v) { this.portOfLoading = v; }

    public int getLineCount() { return lineCount; }
    public void setLineCount(int v) { this.lineCount = v; }

    public String getCurrencyCode() { return currencyCode; }
    public void setCurrencyCode(String v) { this.currencyCode = v; }

    /**
     * Hull certificate approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCertificateWithinAuthority(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull certificate screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCertificateWithinTolerance(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Hull certificate reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCertificateWithinAppetite(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
