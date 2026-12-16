/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPortMapper - generated from the policy administration domain model; maintained by hand since 2019-05-04.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives hull port when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1996-04-16
 */
@Component
public class HullPortMapper {

    public HullPortDto toDto(HullPort source) {
        HullPortDto dto = new HullPortDto();
        dto.setPortNo(source.getPortNo());
        dto.setHullRef(source.getHullRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setPriority(source.getPriority());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setRemarks(source.getRemarks());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public HullPort toEntity(HullPortDto dto) {
        HullPort entity = new HullPort();
        entity.setPortNo(dto.getPortNo());
        entity.setHullRef(dto.getHullRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPriority(dto.getPriority());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setRemarks(dto.getRemarks());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Hull port allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPortWithinCapacity(BigDecimal ratePct) {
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
     * Hull port posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPortWithinLimit(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull port extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPortWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
