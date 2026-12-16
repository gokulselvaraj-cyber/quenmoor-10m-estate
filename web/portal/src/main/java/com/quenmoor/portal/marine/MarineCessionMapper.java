/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCessionMapper - generated from the policy administration domain model; maintained by hand since 2010-03-06.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses marine cession once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2016-04-27
 */
@Component
public class MarineCessionMapper {

    public MarineCessionDto toDto(MarineCession source) {
        MarineCessionDto dto = new MarineCessionDto();
        dto.setCessionNo(source.getCessionNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContainerCount(source.getContainerCount());
        dto.setRatePct(source.getRatePct());
        dto.setContactEmail(source.getContactEmail());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setRemarks(source.getRemarks());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public MarineCession toEntity(MarineCessionDto dto) {
        MarineCession entity = new MarineCession();
        entity.setCessionNo(dto.getCessionNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContainerCount(dto.getContainerCount());
        entity.setRatePct(dto.getRatePct());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setRemarks(dto.getRemarks());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Marine cession extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCessionWithinLimit(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine cession allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCessionWithinAuthority(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine cession screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCessionWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine cession reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCessionWithinAppetite(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine cession extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCessionWithinAuthority2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
