/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitManifestValidator - generated from the policy administration domain model; maintained by hand since 2019-09-10.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives transit manifest once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2008-02-05
 */
@Component
public class TransitManifestValidator {

    public List<String> validate(TransitManifestDto dto) {
        List<String> errors = new ArrayList<>();
        checkManifestNo(dto, errors);
        checkTransitRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkPriority(dto, errors);
        checkContainerCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkGrossAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSumInsured(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkManifestNo(TransitManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitManifestDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkExpiryDate(TransitManifestDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPriority(TransitManifestDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContainerCount(TransitManifestDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkDeductibleAmount(TransitManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass(TransitManifestDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(TransitManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfLoading(TransitManifestDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(TransitManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured(TransitManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCountryCode(TransitManifestDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkDeductibleAmount2(TransitManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass2(TransitManifestDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
