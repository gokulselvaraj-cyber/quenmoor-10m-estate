/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2022-09-16.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags cargo adjuster for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2022-09-16
 */
@Component
public class CargoAdjusterValidator {

    public List<String> validate(CargoAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkCargoRef(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkQuantity(CargoAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag(CargoAdjusterDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag(CargoAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount(CargoAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs(CargoAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity2(CargoAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag2(CargoAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(CargoAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRemarks2(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks3(CargoAdjusterDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
