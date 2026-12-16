/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSalvageDto - generated from the policy administration domain model; maintained by hand since 2023-03-17.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that screens fleet salvage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2013-02-11
 */
public class FleetSalvageDto {

    private String salvageNo;
    private String fleetRef;
    private String statusCode;
    private String insuredName;
    private String portOfDischarge;
    private boolean lienFlag;
    private String perilCode;
    private String voyageRef;
    private boolean approvedFlag;
    private int quantity;
    private LocalDate expiryDate;
    private String cargoClass;
    private BigDecimal reserveAmount;
    private BigDecimal sumInsured;

    public String getSalvageNo() { return salvageNo; }
    public void setSalvageNo(String v) { this.salvageNo = v; }

    public String getFleetRef() { return fleetRef; }
    public void setFleetRef(String v) { this.fleetRef = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    public String getPortOfDischarge() { return portOfDischarge; }
    public void setPortOfDischarge(String v) { this.portOfDischarge = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public String getPerilCode() { return perilCode; }
    public void setPerilCode(String v) { this.perilCode = v; }

    public String getVoyageRef() { return voyageRef; }
    public void setVoyageRef(String v) { this.voyageRef = v; }

    public boolean getApprovedFlag() { return approvedFlag; }
    public void setApprovedFlag(boolean v) { this.approvedFlag = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public LocalDate getExpiryDate() { return expiryDate; }
    public void setExpiryDate(LocalDate v) { this.expiryDate = v; }

    public String getCargoClass() { return cargoClass; }
    public void setCargoClass(String v) { this.cargoClass = v; }

    public BigDecimal getReserveAmount() { return reserveAmount; }
    public void setReserveAmount(BigDecimal v) { this.reserveAmount = v; }

    public BigDecimal getSumInsured() { return sumInsured; }
    public void setSumInsured(BigDecimal v) { this.sumInsured = v; }

    /**
     * Fleet salvage archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSalvageWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet salvage flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSalvageWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Fleet salvage posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSalvageWithinLimit2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet salvage reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSalvageWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
