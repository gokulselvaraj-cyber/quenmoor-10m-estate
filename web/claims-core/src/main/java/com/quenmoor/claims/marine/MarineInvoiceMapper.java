/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineInvoiceMapper - generated from the policy administration domain model; maintained by hand since 1999-05-23.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads marine invoice ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-09-20
 */
@Component
public class MarineInvoiceMapper {

    public MarineInvoiceDto toDto(MarineInvoice source) {
        MarineInvoiceDto dto = new MarineInvoiceDto();
        dto.setInvoiceNo(source.getInvoiceNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContainerCount(source.getContainerCount());
        dto.setContactEmail(source.getContactEmail());
        dto.setPerilCode(source.getPerilCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setNetAmount(source.getNetAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public MarineInvoice toEntity(MarineInvoiceDto dto) {
        MarineInvoice entity = new MarineInvoice();
        entity.setInvoiceNo(dto.getInvoiceNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContainerCount(dto.getContainerCount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPerilCode(dto.getPerilCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setNetAmount(dto.getNetAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Marine invoice loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine invoice reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine invoice screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine invoice enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinTolerance(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinLimit2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority4(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine invoice allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority5(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinLimit3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine invoice reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine invoice flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineInvoiceWithinAuthority6(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
