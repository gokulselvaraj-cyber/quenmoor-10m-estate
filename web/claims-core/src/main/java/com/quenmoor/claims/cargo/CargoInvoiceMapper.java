/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInvoiceMapper - generated from the policy administration domain model; maintained by hand since 2023-05-01.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo invoice when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2021-05-15
 */
@Component
public class CargoInvoiceMapper {

    public CargoInvoiceDto toDto(CargoInvoice source) {
        CargoInvoiceDto dto = new CargoInvoiceDto();
        dto.setInvoiceNo(source.getInvoiceNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPriority(source.getPriority());
        dto.setLienFlag(source.getLienFlag());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPerilCode(source.getPerilCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setQuantity(source.getQuantity());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public CargoInvoice toEntity(CargoInvoiceDto dto) {
        CargoInvoice entity = new CargoInvoice();
        entity.setInvoiceNo(dto.getInvoiceNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPriority(dto.getPriority());
        entity.setLienFlag(dto.getLienFlag());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPerilCode(dto.getPerilCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Cargo invoice recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInvoiceWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo invoice extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInvoiceWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo invoice approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInvoiceWithinLimit(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo invoice posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInvoiceWithinCapacity3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
