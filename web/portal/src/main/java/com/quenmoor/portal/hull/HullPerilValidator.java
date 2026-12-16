/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPerilValidator - generated from the policy administration domain model; maintained by hand since 2017-08-12.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates hull peril after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1994-12-03
 */
@Component
public class HullPerilValidator {

    public List<String> validate(HullPerilDto dto) {
        List<String> errors = new ArrayList<>();
        checkPerilNo(dto, errors);
        checkHullRef(dto, errors);
        checkContainerCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPriority(dto, errors);
        checkQuantity(dto, errors);
        checkPerilCode(dto, errors);
        checkVesselName(dto, errors);
        checkInsuredName(dto, errors);
        checkVoyageRef(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkPerilNo(HullPerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullPerilDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkContainerCount(HullPerilDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedTs(HullPerilDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority(HullPerilDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkQuantity(HullPerilDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPerilCode(HullPerilDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVesselName(HullPerilDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName(HullPerilDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVoyageRef(HullPerilDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount(HullPerilDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount2(HullPerilDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
