/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullHoldMapper - generated from the policy administration domain model; maintained by hand since 2005-11-27.
 */
package com.quenmoor.portal.hull;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts hull hold when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2012-09-22
 */
@Component
public class HullHoldMapper {

    public HullHoldDto toDto(HullHold source) {
        HullHoldDto dto = new HullHoldDto();
        dto.setHoldNo(source.getHoldNo());
        dto.setHullRef(source.getHullRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPriority(source.getPriority());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setStatusCode(source.getStatusCode());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public HullHold toEntity(HullHoldDto dto) {
        HullHold entity = new HullHold();
        entity.setHoldNo(dto.getHoldNo());
        entity.setHullRef(dto.getHullRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPriority(dto.getPriority());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setStatusCode(dto.getStatusCode());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Hull hold archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAppetite(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity4(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity5(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity6(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority4(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAppetite2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit5(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority5(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAppetite3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit6(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAppetite4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
