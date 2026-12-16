/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClauseMapper - generated from the policy administration domain model; maintained by hand since 2013-02-03.
 */
package com.quenmoor.claims.cargo;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo clause when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-12-01
 */
@Component
public class CargoClauseMapper {

    public CargoClauseDto toDto(CargoClause source) {
        CargoClauseDto dto = new CargoClauseDto();
        dto.setClauseNo(source.getClauseNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setLineCount(source.getLineCount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setLienFlag(source.getLienFlag());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setContactEmail(source.getContactEmail());
        return dto;
    }

    public CargoClause toEntity(CargoClauseDto dto) {
        CargoClause entity = new CargoClause();
        entity.setClauseNo(dto.getClauseNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLineCount(dto.getLineCount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setContactEmail(dto.getContactEmail());
        return entity;
    }

    /**
     * Cargo clause loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinCapacity(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinCapacity2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinCapacity3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinAppetite(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit4(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinCapacity4(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinAppetite3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit5(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit6(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo clause archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClauseWithinLimit7(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
