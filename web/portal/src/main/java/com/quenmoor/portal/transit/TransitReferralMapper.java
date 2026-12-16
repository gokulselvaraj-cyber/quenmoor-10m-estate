/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReferralMapper - generated from the policy administration domain model; maintained by hand since 2015-10-12.
 */
package com.quenmoor.portal.transit;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts transit referral ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2012-11-19
 */
@Component
public class TransitReferralMapper {

    public TransitReferralDto toDto(TransitReferral source) {
        TransitReferralDto dto = new TransitReferralDto();
        dto.setReferralNo(source.getReferralNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setLineCount(source.getLineCount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCargoClass(source.getCargoClass());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPriority(source.getPriority());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public TransitReferral toEntity(TransitReferralDto dto) {
        TransitReferral entity = new TransitReferral();
        entity.setReferralNo(dto.getReferralNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLineCount(dto.getLineCount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCargoClass(dto.getCargoClass());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPriority(dto.getPriority());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Transit referral validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinLimit(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinLimit2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite5(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinLimit3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAuthority2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite6(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinTolerance(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAppetite7(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinTolerance2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinLimit4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinTolerance3(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinAuthority3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit referral validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinTolerance4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinTolerance5(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit referral flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReferralWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
