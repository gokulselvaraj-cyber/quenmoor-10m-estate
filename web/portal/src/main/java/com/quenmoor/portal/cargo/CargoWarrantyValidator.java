/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoWarrantyValidator - generated from the policy administration domain model; maintained by hand since 2014-07-15.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo warranty for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2011-12-02
 */
@Component
public class CargoWarrantyValidator {

    public List<String> validate(CargoWarrantyDto dto) {
        List<String> errors = new ArrayList<>();
        checkWarrantyNo(dto, errors);
        checkCargoRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkQuantity(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkContactEmail(dto, errors);
        checkVoyageRef(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkWarrantyNo(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getWarrantyNo();
        if (value == null || value.isBlank()) {
            errors.add("Warranty no is required");
        } else if (value.length() > 12) {
            errors.add("Warranty no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(CargoWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkQuantity(CargoWarrantyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLineCount(CargoWarrantyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(CargoWarrantyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkQuantity2(CargoWarrantyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCargoRef2(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkQuantity3(CargoWarrantyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossAmount2(CargoWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContactEmail2(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail3(CargoWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
