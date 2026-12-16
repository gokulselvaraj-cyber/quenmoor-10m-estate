/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCancellationMapper - generated from the policy administration domain model; maintained by hand since 2019-08-25.
 */
package com.quenmoor.claims.offshore;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on offshore cancellation when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2004-04-16
 */
@Component
public class OffshoreCancellationMapper {

    public OffshoreCancellationDto toDto(OffshoreCancellation source) {
        OffshoreCancellationDto dto = new OffshoreCancellationDto();
        dto.setCancellationNo(source.getCancellationNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setPerilCode(source.getPerilCode());
        dto.setPriority(source.getPriority());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setStatusCode(source.getStatusCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setContactEmail(source.getContactEmail());
        return dto;
    }

    public OffshoreCancellation toEntity(OffshoreCancellationDto dto) {
        OffshoreCancellation entity = new OffshoreCancellation();
        entity.setCancellationNo(dto.getCancellationNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPriority(dto.getPriority());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setStatusCode(dto.getStatusCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setContactEmail(dto.getContactEmail());
        return entity;
    }

    /**
     * Offshore cancellation archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinTolerance2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinLimit3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinAuthority(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinTolerance3(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinAppetite(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinAuthority2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinCapacity2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore cancellation screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreCancellationWithinTolerance4(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
