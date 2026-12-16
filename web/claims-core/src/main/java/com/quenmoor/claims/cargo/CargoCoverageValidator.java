/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCoverageValidator - generated from the policy administration domain model; maintained by hand since 2000-08-07.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates cargo coverage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2013-08-25
 */
@Component
public class CargoCoverageValidator {

    public List<String> validate(CargoCoverageDto dto) {
        List<String> errors = new ArrayList<>();
        checkCoverageNo(dto, errors);
        checkCargoRef(dto, errors);
        checkContactEmail(dto, errors);
        checkVesselName(dto, errors);
        checkContainerCount(dto, errors);
        checkLienFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkRemarks(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkCoverageNo(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getCoverageNo();
        if (value == null || value.isBlank()) {
            errors.add("Coverage no is required");
        } else if (value.length() > 12) {
            errors.add("Coverage no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkContactEmail(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContainerCount(CargoCoverageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLienFlag(CargoCoverageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkInsuredName(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkRemarks(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount(CargoCoverageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(CargoCoverageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCurrencyCode(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(CargoCoverageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkRemarks2(CargoCoverageDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
