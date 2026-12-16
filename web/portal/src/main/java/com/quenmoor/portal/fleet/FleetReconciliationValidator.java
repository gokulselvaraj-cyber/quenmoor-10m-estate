/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliationValidator - generated from the policy administration domain model; maintained by hand since 1995-08-01.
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
 * Component that enriches fleet reconciliation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1999-04-16
 */
@Component
public class FleetReconciliationValidator {

    public List<String> validate(FleetReconciliationDto dto) {
        List<String> errors = new ArrayList<>();
        checkReconciliationNo(dto, errors);
        checkFleetRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkInsuredName(dto, errors);
        checkExpiryDate(dto, errors);
        checkCreatedTs(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkReconciliationNo(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(FleetReconciliationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInsuredName(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate(FleetReconciliationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedTs(FleetReconciliationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCurrencyCode(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(FleetReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag2(FleetReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading2(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkReconciliationNo2(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag3(FleetReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName2(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkFleetRef2(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode2(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading3(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkInsuredName3(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs2(FleetReconciliationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReconciliationNo3(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading4(FleetReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
