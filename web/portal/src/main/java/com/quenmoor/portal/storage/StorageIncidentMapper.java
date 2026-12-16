/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageIncidentMapper - generated from the policy administration domain model; maintained by hand since 1998-10-23.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts storage incident once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2010-11-05
 */
@Component
public class StorageIncidentMapper {

    public StorageIncidentDto toDto(StorageIncident source) {
        StorageIncidentDto dto = new StorageIncidentDto();
        dto.setIncidentNo(source.getIncidentNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setRatePct(source.getRatePct());
        dto.setQuantity(source.getQuantity());
        dto.setPerilCode(source.getPerilCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        return dto;
    }

    public StorageIncident toEntity(StorageIncidentDto dto) {
        StorageIncident entity = new StorageIncident();
        entity.setIncidentNo(dto.getIncidentNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setRatePct(dto.getRatePct());
        entity.setQuantity(dto.getQuantity());
        entity.setPerilCode(dto.getPerilCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        return entity;
    }

    /**
     * Storage incident approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageIncidentWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage incident reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageIncidentWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage incident posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageIncidentWithinLimit2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
