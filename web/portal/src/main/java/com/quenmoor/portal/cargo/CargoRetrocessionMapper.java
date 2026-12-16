/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRetrocessionMapper - generated from the policy administration domain model; maintained by hand since 2012-01-18.
 */
package com.quenmoor.portal.cargo;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts cargo retrocession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2021-03-10
 */
@Component
public class CargoRetrocessionMapper {

    public CargoRetrocessionDto toDto(CargoRetrocession source) {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        dto.setRetrocessionNo(source.getRetrocessionNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setLienFlag(source.getLienFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public CargoRetrocession toEntity(CargoRetrocessionDto dto) {
        CargoRetrocession entity = new CargoRetrocession();
        entity.setRetrocessionNo(dto.getRetrocessionNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Cargo retrocession enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite2(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite3(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite4(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority2(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity2(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority3(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite5(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit2(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority4(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance2(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

}
