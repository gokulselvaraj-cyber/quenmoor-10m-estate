/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceEndorsementMapper - generated from the policy administration domain model; maintained by hand since 2002-10-07.
 */
package com.quenmoor.portal.reinsurance;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance endorsement for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1998-05-06
 */
@Component
public class ReinsuranceEndorsementMapper {

    public ReinsuranceEndorsementDto toDto(ReinsuranceEndorsement source) {
        ReinsuranceEndorsementDto dto = new ReinsuranceEndorsementDto();
        dto.setEndorsementNo(source.getEndorsementNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setStatusCode(source.getStatusCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCargoClass(source.getCargoClass());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public ReinsuranceEndorsement toEntity(ReinsuranceEndorsementDto dto) {
        ReinsuranceEndorsement entity = new ReinsuranceEndorsement();
        entity.setEndorsementNo(dto.getEndorsementNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setStatusCode(dto.getStatusCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCargoClass(dto.getCargoClass());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Reinsurance endorsement loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinLimit(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinLimit2(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority2(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite2(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance2(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite3(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite4(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority3(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority4(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

}
