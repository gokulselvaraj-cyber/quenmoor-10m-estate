/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAccumulationMapper - generated from the policy administration domain model; maintained by hand since 1995-12-24.
 */
package com.quenmoor.portal.offshore;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts offshore accumulation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2024-11-14
 */
@Component
public class OffshoreAccumulationMapper {

    public OffshoreAccumulationDto toDto(OffshoreAccumulation source) {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        dto.setAccumulationNo(source.getAccumulationNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setInsuredName(source.getInsuredName());
        dto.setStatusCode(source.getStatusCode());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public OffshoreAccumulation toEntity(OffshoreAccumulationDto dto) {
        OffshoreAccumulation entity = new OffshoreAccumulation();
        entity.setAccumulationNo(dto.getAccumulationNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setInsuredName(dto.getInsuredName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Offshore accumulation loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance2(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance3(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAuthority(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite2(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite3(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite4(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinCapacity2(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance4(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite5(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

}
