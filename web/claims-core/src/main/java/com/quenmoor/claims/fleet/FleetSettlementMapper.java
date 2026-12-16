/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSettlementMapper - generated from the policy administration domain model; maintained by hand since 2008-03-19.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates fleet settlement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2021-10-22
 */
@Component
public class FleetSettlementMapper {

    public FleetSettlementDto toDto(FleetSettlement source) {
        FleetSettlementDto dto = new FleetSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setLienFlag(source.getLienFlag());
        dto.setCountryCode(source.getCountryCode());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setRatePct(source.getRatePct());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public FleetSettlement toEntity(FleetSettlementDto dto) {
        FleetSettlement entity = new FleetSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCountryCode(dto.getCountryCode());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setRatePct(dto.getRatePct());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Fleet settlement loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet settlement reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet settlement enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet settlement reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet settlement flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet settlement posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSettlementWithinCapacity2(BigDecimal sumInsured) {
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
