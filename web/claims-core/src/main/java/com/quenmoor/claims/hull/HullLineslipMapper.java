/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLineslipMapper - generated from the policy administration domain model; maintained by hand since 2013-06-08.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves hull lineslip after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2018-01-07
 */
@Component
public class HullLineslipMapper {

    public HullLineslipDto toDto(HullLineslip source) {
        HullLineslipDto dto = new HullLineslipDto();
        dto.setLineslipNo(source.getLineslipNo());
        dto.setHullRef(source.getHullRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCargoClass(source.getCargoClass());
        dto.setSumInsured(source.getSumInsured());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public HullLineslip toEntity(HullLineslipDto dto) {
        HullLineslip entity = new HullLineslip();
        entity.setLineslipNo(dto.getLineslipNo());
        entity.setHullRef(dto.getHullRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSumInsured(dto.getSumInsured());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Hull lineslip allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLineslipWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Hull lineslip screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLineslipWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Hull lineslip re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLineslipWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull lineslip reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullLineslipWithinAppetite2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
