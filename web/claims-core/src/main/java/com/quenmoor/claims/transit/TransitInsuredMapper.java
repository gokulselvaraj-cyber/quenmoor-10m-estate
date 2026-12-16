/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredMapper - generated from the policy administration domain model; maintained by hand since 2025-04-22.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts transit insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-11-04
 */
@Component
public class TransitInsuredMapper {

    public TransitInsuredDto toDto(TransitInsured source) {
        TransitInsuredDto dto = new TransitInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setRemarks(source.getRemarks());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCountryCode(source.getCountryCode());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public TransitInsured toEntity(TransitInsuredDto dto) {
        TransitInsured entity = new TransitInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setRemarks(dto.getRemarks());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCountryCode(dto.getCountryCode());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Transit insured validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit(int insuredNo) {
        final int limit = 10;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit2(int insuredNo) {
        final int limit = 10;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity2(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAppetite(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit3(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAppetite2(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance2(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority2(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance3(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity3(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance4(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority3(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity4(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority4(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority5(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity5(int insuredNo) {
        final int limit = 10;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

}
