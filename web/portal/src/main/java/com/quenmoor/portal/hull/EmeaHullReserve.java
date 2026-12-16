/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * EmeaHullReserve - generated from the policy administration domain model; maintained by hand since 2009-11-21.
 */
package com.quenmoor.portal.hull;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that screens emea hull reserve before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1996-12-01
 */
@Entity
@Table(name = "EMEA_HULL_RESERVE", schema = "QNM")
public class EmeaHullReserve {

    @Id
    @Column(name = "RESERVE_NO", length = 12)
    private String reserveNo;

    @Column(name = "HULL_REF", length = 16)
    private String hullRef;

    @Column(name = "GROSS_AMOUNT")
    private BigDecimal grossAmount;

    @Column(name = "VESSEL_NAME", length = 40)
    private String vesselName;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "VOYAGE_REF", length = 16)
    private String voyageRef;

    @Column(name = "PORT_OF_LOADING", length = 5)
    private String portOfLoading;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "NET_AMOUNT")
    private BigDecimal netAmount;

    protected EmeaHullReserve() {
        // required by the persistence provider
    }

    public String getReserveNo() {
        return reserveNo;
    }

    public void setReserveNo(String reserveNo) {
        this.reserveNo = reserveNo;
    }

    public String getHullRef() {
        return hullRef;
    }

    public void setHullRef(String hullRef) {
        this.hullRef = hullRef;
    }

    public BigDecimal getGrossAmount() {
        return grossAmount;
    }

    public void setGrossAmount(BigDecimal grossAmount) {
        this.grossAmount = grossAmount;
    }

    public String getVesselName() {
        return vesselName;
    }

    public void setVesselName(String vesselName) {
        this.vesselName = vesselName;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getVoyageRef() {
        return voyageRef;
    }

    public void setVoyageRef(String voyageRef) {
        this.voyageRef = voyageRef;
    }

    public String getPortOfLoading() {
        return portOfLoading;
    }

    public void setPortOfLoading(String portOfLoading) {
        this.portOfLoading = portOfLoading;
    }

    public String getCargoClass() {
        return cargoClass;
    }

    public void setCargoClass(String cargoClass) {
        this.cargoClass = cargoClass;
    }

    public String getPortOfDischarge() {
        return portOfDischarge;
    }

    public void setPortOfDischarge(String portOfDischarge) {
        this.portOfDischarge = portOfDischarge;
    }

    public BigDecimal getNetAmount() {
        return netAmount;
    }

    public void setNetAmount(BigDecimal netAmount) {
        this.netAmount = netAmount;
    }

}
