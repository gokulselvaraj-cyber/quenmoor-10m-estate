/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2025-02-19.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates fleet instalment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2006-12-13
 */
@Component
public class FleetInstalmentValidator {

    public List<String> validate(FleetInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkFleetRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkVesselName(dto, errors);
        checkContainerCount(dto, errors);
        checkGrossAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkVoyageRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(FleetInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetInstalmentDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(FleetInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount(FleetInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs(FleetInstalmentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVesselName(FleetInstalmentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContainerCount(FleetInstalmentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossAmount(FleetInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured(FleetInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVoyageRef(FleetInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(FleetInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkQuantity(FleetInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
