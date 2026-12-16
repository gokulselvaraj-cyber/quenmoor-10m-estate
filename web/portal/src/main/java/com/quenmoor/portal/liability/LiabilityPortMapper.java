/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPortMapper - generated from the policy administration domain model; maintained by hand since 1997-01-26.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches liability port for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1997-11-12
 */
@Component
public class LiabilityPortMapper {

    public LiabilityPortDto toDto(LiabilityPort source) {
        LiabilityPortDto dto = new LiabilityPortDto();
        dto.setPortNo(source.getPortNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public LiabilityPort toEntity(LiabilityPortDto dto) {
        LiabilityPort entity = new LiabilityPort();
        entity.setPortNo(dto.getPortNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Liability port posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinLimit(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinLimit2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinAuthority(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance4(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinAppetite(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinLimit3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinAuthority2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability port extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinLimit4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability port archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinLimit5(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
