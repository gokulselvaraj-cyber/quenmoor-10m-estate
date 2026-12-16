/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitVesselValidator - generated from the policy administration domain model; maintained by hand since 2023-07-17.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit vessel for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-11-05
 */
@Component
public class TransitVesselValidator {

    public List<String> validate(TransitVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkTransitRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCountryCode(dto, errors);
        checkPerilCode(dto, errors);
        checkReserveAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkCreatedTs(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkVesselNo(TransitVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitVesselDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(TransitVesselDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCountryCode(TransitVesselDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPerilCode(TransitVesselDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkReserveAmount(TransitVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContactEmail(TransitVesselDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCreatedTs(TransitVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCancelledFlag(TransitVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag2(TransitVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag3(TransitVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedTs2(TransitVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount2(TransitVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPerilCode2(TransitVesselDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContactEmail2(TransitVesselDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveAmount3(TransitVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
