/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetJournalMapper - generated from the policy administration domain model; maintained by hand since 2005-11-11.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on fleet journal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2000-10-26
 */
@Component
public class FleetJournalMapper {

    public FleetJournalDto toDto(FleetJournal source) {
        FleetJournalDto dto = new FleetJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public FleetJournal toEntity(FleetJournalDto dto) {
        FleetJournal entity = new FleetJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Fleet journal reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit2(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity2(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite2(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite3(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit3(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite4(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity3(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit4(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority2(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit5(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit6(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance2(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority3(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity4(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority4(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority5(int journalNo) {
        final int limit = 250;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit7(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance3(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance4(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance5(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite5(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

}
