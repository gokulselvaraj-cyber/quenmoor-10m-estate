/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineDeductibleMapper - generated from the policy administration domain model; maintained by hand since 2008-08-02.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags marine deductible once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1994-05-11
 */
@Component
public class MarineDeductibleMapper {

    public MarineDeductibleDto toDto(MarineDeductible source) {
        MarineDeductibleDto dto = new MarineDeductibleDto();
        dto.setDeductibleNo(source.getDeductibleNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setLineCount(source.getLineCount());
        dto.setSumInsured(source.getSumInsured());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setStatusCode(source.getStatusCode());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setInsuredName(source.getInsuredName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPriority(source.getPriority());
        return dto;
    }

    public MarineDeductible toEntity(MarineDeductibleDto dto) {
        MarineDeductible entity = new MarineDeductible();
        entity.setDeductibleNo(dto.getDeductibleNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setLineCount(dto.getLineCount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setStatusCode(dto.getStatusCode());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPriority(dto.getPriority());
        return entity;
    }

    /**
     * Marine deductible posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit(BigDecimal reserveAmount) {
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
     * Marine deductible reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite2(BigDecimal reserveAmount) {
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
     * Marine deductible enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit4(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite3(BigDecimal sumInsured) {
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
     * Marine deductible extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite4(BigDecimal sumInsured) {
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
     * Marine deductible posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit5(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite5(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite6(BigDecimal sumInsured) {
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
     * Marine deductible approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAuthority2(BigDecimal reserveAmount) {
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
     * Marine deductible re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite7(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
