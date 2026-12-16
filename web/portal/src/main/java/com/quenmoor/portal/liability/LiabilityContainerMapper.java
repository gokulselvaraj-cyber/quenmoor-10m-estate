/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityContainerMapper - generated from the policy administration domain model; maintained by hand since 2004-03-18.
 */
package com.quenmoor.portal.liability;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives liability container after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2024-11-11
 */
@Component
public class LiabilityContainerMapper {

    public LiabilityContainerDto toDto(LiabilityContainer source) {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        dto.setContainerNo(source.getContainerNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setLienFlag(source.getLienFlag());
        dto.setRemarks(source.getRemarks());
        dto.setPerilCode(source.getPerilCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public LiabilityContainer toEntity(LiabilityContainerDto dto) {
        LiabilityContainer entity = new LiabilityContainer();
        entity.setContainerNo(dto.getContainerNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLienFlag(dto.getLienFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setPerilCode(dto.getPerilCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Liability container re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity2(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity3(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinTolerance(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity4(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite2(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit2(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity5(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity6(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite3(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority2(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAuthority3(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit3(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit4(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite4(int containerNo) {
        final int limit = 50;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity7(int containerNo) {
        final int limit = 250;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite5(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity8(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite6(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite7(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinTolerance2(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity9(int containerNo) {
        final int limit = 20000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinAppetite8(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

}
