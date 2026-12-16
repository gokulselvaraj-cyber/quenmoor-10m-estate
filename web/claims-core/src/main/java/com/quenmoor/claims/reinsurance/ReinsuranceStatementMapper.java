/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceStatementMapper - generated from the policy administration domain model; maintained by hand since 2005-08-15.
 */
package com.quenmoor.claims.reinsurance;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads reinsurance statement for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2021-07-22
 */
@Component
public class ReinsuranceStatementMapper {

    public ReinsuranceStatementDto toDto(ReinsuranceStatement source) {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setInsuredName(source.getInsuredName());
        dto.setVesselName(source.getVesselName());
        dto.setCountryCode(source.getCountryCode());
        dto.setStatusCode(source.getStatusCode());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public ReinsuranceStatement toEntity(ReinsuranceStatementDto dto) {
        ReinsuranceStatement entity = new ReinsuranceStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVesselName(dto.getVesselName());
        entity.setCountryCode(dto.getCountryCode());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Reinsurance statement recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit2(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit3(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit4(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit5(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance3(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite3(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance4(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite4(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance5(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance6(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance7(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance8(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

}
