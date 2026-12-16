/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreTreatyMapper - generated from the policy administration domain model; maintained by hand since 2012-02-06.
 */
package com.quenmoor.portal.offshore;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses offshore treaty when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2025-10-19
 */
@Component
public class OffshoreTreatyMapper {

    public OffshoreTreatyDto toDto(OffshoreTreaty source) {
        OffshoreTreatyDto dto = new OffshoreTreatyDto();
        dto.setTreatyNo(source.getTreatyNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPerilCode(source.getPerilCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setQuantity(source.getQuantity());
        dto.setCountryCode(source.getCountryCode());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public OffshoreTreaty toEntity(OffshoreTreatyDto dto) {
        OffshoreTreaty entity = new OffshoreTreaty();
        entity.setTreatyNo(dto.getTreatyNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPerilCode(dto.getPerilCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setQuantity(dto.getQuantity());
        entity.setCountryCode(dto.getCountryCode());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Offshore treaty reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAuthority2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAppetite3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinLimit2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinLimit3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinLimit4(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore treaty recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreTreatyWithinAppetite4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
