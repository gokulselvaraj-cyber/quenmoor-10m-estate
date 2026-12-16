/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCarrierMapper - generated from the policy administration domain model; maintained by hand since 2000-11-13.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on cargo carrier for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2002-03-28
 */
@Component
public class CargoCarrierMapper {

    public CargoCarrierDto toDto(CargoCarrier source) {
        CargoCarrierDto dto = new CargoCarrierDto();
        dto.setCarrierNo(source.getCarrierNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setInsuredName(source.getInsuredName());
        dto.setPriority(source.getPriority());
        dto.setRemarks(source.getRemarks());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public CargoCarrier toEntity(CargoCarrierDto dto) {
        CargoCarrier entity = new CargoCarrier();
        entity.setCarrierNo(dto.getCarrierNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setInsuredName(dto.getInsuredName());
        entity.setPriority(dto.getPriority());
        entity.setRemarks(dto.getRemarks());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Cargo carrier reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCarrierWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo carrier archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCarrierWithinAppetite(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Cargo carrier enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCarrierWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo carrier re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCarrierWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
