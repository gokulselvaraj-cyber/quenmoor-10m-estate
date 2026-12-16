/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullBordereauValidator - generated from the policy administration domain model; maintained by hand since 2008-09-11.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull bordereau before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2022-03-02
 */
@Component
public class HullBordereauValidator {

    public List<String> validate(HullBordereauDto dto) {
        List<String> errors = new ArrayList<>();
        checkBordereauNo(dto, errors);
        checkHullRef(dto, errors);
        checkQuantity(dto, errors);
        checkCountryCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkStatusCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPriority(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkBordereauNo(HullBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullBordereauDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkQuantity(HullBordereauDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCountryCode(HullBordereauDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCancelledFlag(HullBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContactEmail(HullBordereauDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode(HullBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount(HullBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs(HullBordereauDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCurrencyCode(HullBordereauDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPriority(HullBordereauDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfLoading(HullBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode2(HullBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContactEmail2(HullBordereauDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
