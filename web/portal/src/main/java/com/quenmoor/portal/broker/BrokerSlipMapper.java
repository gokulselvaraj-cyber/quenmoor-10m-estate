/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerSlipMapper - generated from the policy administration domain model; maintained by hand since 2018-09-21.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves broker slip for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1995-02-17
 */
@Component
public class BrokerSlipMapper {

    public BrokerSlipDto toDto(BrokerSlip source) {
        BrokerSlipDto dto = new BrokerSlipDto();
        dto.setSlipNo(source.getSlipNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setStatusCode(source.getStatusCode());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public BrokerSlip toEntity(BrokerSlipDto dto) {
        BrokerSlip entity = new BrokerSlip();
        entity.setSlipNo(dto.getSlipNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setStatusCode(dto.getStatusCode());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Broker slip enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSlipWithinCapacity(BigDecimal reserveAmount) {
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
     * Broker slip recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSlipWithinCapacity2(BigDecimal ratePct) {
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
     * Broker slip loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSlipWithinAuthority(BigDecimal netAmount) {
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
     * Broker slip enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSlipWithinAuthority2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
