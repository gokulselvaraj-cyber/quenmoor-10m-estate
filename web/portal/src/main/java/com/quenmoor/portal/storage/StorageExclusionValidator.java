/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageExclusionValidator - generated from the policy administration domain model; maintained by hand since 2011-06-12.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates storage exclusion for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-03-21
 */
@Component
public class StorageExclusionValidator {

    public List<String> validate(StorageExclusionDto dto) {
        List<String> errors = new ArrayList<>();
        checkExclusionNo(dto, errors);
        checkStorageRef(dto, errors);
        checkVesselName(dto, errors);
        checkExpiryDate(dto, errors);
        checkQuantity(dto, errors);
        checkRatePct(dto, errors);
        checkEffectiveDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkPriority(dto, errors);
        checkContactEmail(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkExclusionNo(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getExclusionNo();
        if (value == null || value.isBlank()) {
            errors.add("Exclusion no is required");
        } else if (value.length() > 12) {
            errors.add("Exclusion no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkVesselName(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkExpiryDate(StorageExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity(StorageExclusionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRatePct(StorageExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkEffectiveDate(StorageExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag(StorageExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount(StorageExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority(StorageExclusionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkDeductibleAmount(StorageExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag2(StorageExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority2(StorageExclusionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag3(StorageExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity2(StorageExclusionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName2(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkApprovedFlag4(StorageExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct2(StorageExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStorageRef2(StorageExclusionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

}
