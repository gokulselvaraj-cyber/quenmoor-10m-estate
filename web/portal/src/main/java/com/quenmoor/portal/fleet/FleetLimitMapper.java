/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLimitMapper - generated from the policy administration domain model; maintained by hand since 2008-11-02.
 */
package com.quenmoor.portal.fleet;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives fleet limit so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-03-02
 */
@Component
public class FleetLimitMapper {

    public FleetLimitDto toDto(FleetLimit source) {
        FleetLimitDto dto = new FleetLimitDto();
        dto.setLimitNo(source.getLimitNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setInsuredName(source.getInsuredName());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCountryCode(source.getCountryCode());
        dto.setQuantity(source.getQuantity());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setLienFlag(source.getLienFlag());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public FleetLimit toEntity(FleetLimitDto dto) {
        FleetLimit entity = new FleetLimit();
        entity.setLimitNo(dto.getLimitNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCountryCode(dto.getCountryCode());
        entity.setQuantity(dto.getQuantity());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Fleet limit recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAppetite3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority5(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAppetite4(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinTolerance3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority6(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet limit reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLimitWithinAuthority7(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
