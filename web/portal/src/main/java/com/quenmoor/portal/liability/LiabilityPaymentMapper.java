/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPaymentMapper - generated from the policy administration domain model; maintained by hand since 2020-08-01.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts liability payment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2008-02-21
 */
@Component
public class LiabilityPaymentMapper {

    public LiabilityPaymentDto toDto(LiabilityPayment source) {
        LiabilityPaymentDto dto = new LiabilityPaymentDto();
        dto.setPaymentNo(source.getPaymentNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setPerilCode(source.getPerilCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public LiabilityPayment toEntity(LiabilityPaymentDto dto) {
        LiabilityPayment entity = new LiabilityPayment();
        entity.setPaymentNo(dto.getPaymentNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPerilCode(dto.getPerilCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Liability payment approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinLimit(BigDecimal reserveAmount) {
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
     * Liability payment screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability payment reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinTolerance2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinCapacity(BigDecimal reserveAmount) {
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
     * Liability payment reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinAppetite2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinAuthority2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinAuthority3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability payment reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPaymentWithinLimit2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
