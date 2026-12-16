/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityLineslipMapper - generated from the policy administration domain model; maintained by hand since 2002-05-05.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves liability lineslip after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2008-11-04
 */
@Component
public class LiabilityLineslipMapper {

    public LiabilityLineslipDto toDto(LiabilityLineslip source) {
        LiabilityLineslipDto dto = new LiabilityLineslipDto();
        dto.setLineslipNo(source.getLineslipNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setStatusCode(source.getStatusCode());
        dto.setCountryCode(source.getCountryCode());
        dto.setPerilCode(source.getPerilCode());
        dto.setRatePct(source.getRatePct());
        dto.setCargoClass(source.getCargoClass());
        dto.setPortOfLoading(source.getPortOfLoading());
        return dto;
    }

    public LiabilityLineslip toEntity(LiabilityLineslipDto dto) {
        LiabilityLineslip entity = new LiabilityLineslip();
        entity.setLineslipNo(dto.getLineslipNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRatePct(dto.getRatePct());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPortOfLoading(dto.getPortOfLoading());
        return entity;
    }

    /**
     * Liability lineslip posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinLimit4(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability lineslip allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLineslipWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
