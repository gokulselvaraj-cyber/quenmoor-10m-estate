/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandShipmentMapper - generated from the policy administration domain model; maintained by hand since 2000-06-26.
 */
package com.quenmoor.portal.inland;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates inland shipment for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2016-12-05
 */
@Component
public class InlandShipmentMapper {

    public InlandShipmentDto toDto(InlandShipment source) {
        InlandShipmentDto dto = new InlandShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setPriority(source.getPriority());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public InlandShipment toEntity(InlandShipmentDto dto) {
        InlandShipment entity = new InlandShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPriority(dto.getPriority());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Inland shipment reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandShipmentWithinAppetite(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland shipment allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandShipmentWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland shipment reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandShipmentWithinAuthority(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland shipment flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandShipmentWithinTolerance(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
