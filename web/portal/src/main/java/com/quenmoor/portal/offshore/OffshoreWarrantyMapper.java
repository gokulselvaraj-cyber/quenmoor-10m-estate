/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreWarrantyMapper - generated from the policy administration domain model; maintained by hand since 1994-09-07.
 */
package com.quenmoor.portal.offshore;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags offshore warranty when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2014-09-27
 */
@Component
public class OffshoreWarrantyMapper {

    public OffshoreWarrantyDto toDto(OffshoreWarranty source) {
        OffshoreWarrantyDto dto = new OffshoreWarrantyDto();
        dto.setWarrantyNo(source.getWarrantyNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setLienFlag(source.getLienFlag());
        dto.setRemarks(source.getRemarks());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setCountryCode(source.getCountryCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public OffshoreWarranty toEntity(OffshoreWarrantyDto dto) {
        OffshoreWarranty entity = new OffshoreWarranty();
        entity.setWarrantyNo(dto.getWarrantyNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setLienFlag(dto.getLienFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCountryCode(dto.getCountryCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Offshore warranty flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinCapacity(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinCapacity2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinCapacity3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinCapacity4(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinAppetite2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinLimit(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance5(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinTolerance6(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore warranty loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreWarrantyWithinAuthority2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
