/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPolicyMapper - generated from the policy administration domain model; maintained by hand since 2003-03-08.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker policy so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2025-07-25
 */
@Component
public class BrokerPolicyMapper {

    public BrokerPolicyDto toDto(BrokerPolicy source) {
        BrokerPolicyDto dto = new BrokerPolicyDto();
        dto.setPolicyNo(source.getPolicyNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setNetAmount(source.getNetAmount());
        dto.setContactEmail(source.getContactEmail());
        dto.setPerilCode(source.getPerilCode());
        dto.setQuantity(source.getQuantity());
        dto.setInsuredName(source.getInsuredName());
        dto.setRemarks(source.getRemarks());
        dto.setLineCount(source.getLineCount());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public BrokerPolicy toEntity(BrokerPolicyDto dto) {
        BrokerPolicy entity = new BrokerPolicy();
        entity.setPolicyNo(dto.getPolicyNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setNetAmount(dto.getNetAmount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPerilCode(dto.getPerilCode());
        entity.setQuantity(dto.getQuantity());
        entity.setInsuredName(dto.getInsuredName());
        entity.setRemarks(dto.getRemarks());
        entity.setLineCount(dto.getLineCount());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Broker policy allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinAuthority(BigDecimal netAmount) {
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
     * Broker policy enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinLimit(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker policy loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinLimit2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker policy enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Broker policy approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinCapacity(BigDecimal netAmount) {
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
     * Broker policy extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Broker policy screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinAppetite(BigDecimal netAmount) {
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
     * Broker policy reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinAppetite2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker policy enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Broker policy loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinAuthority2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker policy re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinTolerance3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Broker policy posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinCapacity3(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker policy screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinTolerance4(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Broker policy loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinCapacity4(BigDecimal netAmount) {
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
     * Broker policy enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinAppetite3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker policy archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerPolicyWithinLimit3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
