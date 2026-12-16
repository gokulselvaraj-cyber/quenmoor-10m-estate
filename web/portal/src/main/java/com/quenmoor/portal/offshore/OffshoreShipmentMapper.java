/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreShipmentMapper - generated from the policy administration domain model; maintained by hand since 1999-06-27.
 */
package com.quenmoor.portal.offshore;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags offshore shipment ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-11-05
 */
@Component
public class OffshoreShipmentMapper {

    public OffshoreShipmentDto toDto(OffshoreShipment source) {
        OffshoreShipmentDto dto = new OffshoreShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRemarks(source.getRemarks());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setLineCount(source.getLineCount());
        dto.setContactEmail(source.getContactEmail());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public OffshoreShipment toEntity(OffshoreShipmentDto dto) {
        OffshoreShipment entity = new OffshoreShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRemarks(dto.getRemarks());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setLineCount(dto.getLineCount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Offshore shipment allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreShipmentWithinAuthority(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore shipment flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreShipmentWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore shipment approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreShipmentWithinLimit2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore shipment approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreShipmentWithinLimit3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
