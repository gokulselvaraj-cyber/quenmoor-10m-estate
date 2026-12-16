/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandShipment - generated from the policy administration domain model; maintained by hand since 2001-03-12.
 */
package com.quenmoor.portal.inland;

import jakarta.persistence.Column;
import jakarta.persistence.Entity;
import jakarta.persistence.Id;
import jakarta.persistence.Table;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that recalculates inland shipment for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2007-01-21
 */
@Entity
@Table(name = "INLAND_SHIPMENT", schema = "QNM")
public class InlandShipment {

    @Id
    @Column(name = "SHIPMENT_NO", length = 12)
    private String shipmentNo;

    @Column(name = "INLAND_REF", length = 10)
    private String inlandRef;

    @Column(name = "LIEN_FLAG")
    private boolean lienFlag;

    @Column(name = "PRIORITY")
    private int priority;

    @Column(name = "BROKER_REF", length = 14)
    private String brokerRef;

    @Column(name = "CARGO_CLASS")
    private String cargoClass;

    @Column(name = "PORT_OF_DISCHARGE", length = 5)
    private String portOfDischarge;

    @Column(name = "CREATED_TS")
    private Instant createdTs;

    @Column(name = "QUANTITY")
    private int quantity;

    @Column(name = "CANCELLED_FLAG")
    private boolean cancelledFlag;

    @Column(name = "COUNTRY_CODE")
    private String countryCode;

    protected InlandShipment() {
        // required by the persistence provider
    }

    public String getShipmentNo() {
        return shipmentNo;
    }

    public void setShipmentNo(String shipmentNo) {
        this.shipmentNo = shipmentNo;
    }

    public String getInlandRef() {
        return inlandRef;
    }

    public void setInlandRef(String inlandRef) {
        this.inlandRef = inlandRef;
    }

    public boolean getLienFlag() {
        return lienFlag;
    }

    public void setLienFlag(boolean lienFlag) {
        this.lienFlag = lienFlag;
    }

    public int getPriority() {
        return priority;
    }

    public void setPriority(int priority) {
        this.priority = priority;
    }

    public String getBrokerRef() {
        return brokerRef;
    }

    public void setBrokerRef(String brokerRef) {
        this.brokerRef = brokerRef;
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

    public Instant getCreatedTs() {
        return createdTs;
    }

    public void setCreatedTs(Instant createdTs) {
        this.createdTs = createdTs;
    }

    public int getQuantity() {
        return quantity;
    }

    public void setQuantity(int quantity) {
        this.quantity = quantity;
    }

    public boolean getCancelledFlag() {
        return cancelledFlag;
    }

    public void setCancelledFlag(boolean cancelledFlag) {
        this.cancelledFlag = cancelledFlag;
    }

    public String getCountryCode() {
        return countryCode;
    }

    public void setCountryCode(String countryCode) {
        this.countryCode = countryCode;
    }

}
