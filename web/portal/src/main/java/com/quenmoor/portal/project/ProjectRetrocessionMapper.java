/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRetrocessionMapper - generated from the policy administration domain model; maintained by hand since 1998-02-02.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates project retrocession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2004-07-26
 */
@Component
public class ProjectRetrocessionMapper {

    public ProjectRetrocessionDto toDto(ProjectRetrocession source) {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        dto.setRetrocessionNo(source.getRetrocessionNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setRatePct(source.getRatePct());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setVesselName(source.getVesselName());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPriority(source.getPriority());
        dto.setContactEmail(source.getContactEmail());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public ProjectRetrocession toEntity(ProjectRetrocessionDto dto) {
        ProjectRetrocession entity = new ProjectRetrocession();
        entity.setRetrocessionNo(dto.getRetrocessionNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRatePct(dto.getRatePct());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setVesselName(dto.getVesselName());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPriority(dto.getPriority());
        entity.setContactEmail(dto.getContactEmail());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Project retrocession validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinLimit(BigDecimal ratePct) {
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
     * Project retrocession validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinAuthority2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinLimit4(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinAppetite(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinAppetite2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project retrocession reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity4(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity5(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinTolerance2(BigDecimal ratePct) {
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
     * Project retrocession posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity6(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project retrocession posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinAppetite3(BigDecimal ratePct) {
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
     * Project retrocession reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity7(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
