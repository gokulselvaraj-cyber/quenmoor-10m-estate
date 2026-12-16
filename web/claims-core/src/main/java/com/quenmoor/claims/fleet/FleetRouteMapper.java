/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRouteMapper - generated from the policy administration domain model; maintained by hand since 2022-02-19.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet route once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2014-10-11
 */
@Component
public class FleetRouteMapper {

    public FleetRouteDto toDto(FleetRoute source) {
        FleetRouteDto dto = new FleetRouteDto();
        dto.setRouteNo(source.getRouteNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setQuantity(source.getQuantity());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setContactEmail(source.getContactEmail());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public FleetRoute toEntity(FleetRouteDto dto) {
        FleetRoute entity = new FleetRoute();
        entity.setRouteNo(dto.getRouteNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setQuantity(dto.getQuantity());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setContactEmail(dto.getContactEmail());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Fleet route flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRouteWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Fleet route reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRouteWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet route validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRouteWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Fleet route archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRouteWithinAuthority2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet route reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRouteWithinTolerance2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
