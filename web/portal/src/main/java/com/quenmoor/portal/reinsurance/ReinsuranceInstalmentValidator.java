/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2021-04-16.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates reinsurance instalment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2000-08-17
 */
@Component
public class ReinsuranceInstalmentValidator {

    public List<String> validate(ReinsuranceInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkContainerCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedBy(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(ReinsuranceInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceInstalmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkContainerCount(ReinsuranceInstalmentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkDeductibleAmount(ReinsuranceInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceInstalmentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount(ReinsuranceInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContactEmail(ReinsuranceInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode(ReinsuranceInstalmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceInstalmentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
