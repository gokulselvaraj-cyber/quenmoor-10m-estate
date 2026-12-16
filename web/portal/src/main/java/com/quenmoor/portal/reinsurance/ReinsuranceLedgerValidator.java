/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceLedgerValidator - generated from the policy administration domain model; maintained by hand since 1997-10-28.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens reinsurance ledger ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2019-07-13
 */
@Component
public class ReinsuranceLedgerValidator {

    public List<String> validate(ReinsuranceLedgerDto dto) {
        List<String> errors = new ArrayList<>();
        checkLedgerNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfLoading(dto, errors);
        checkInsuredName(dto, errors);
        checkExpiryDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkLedgerNo(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkInsuredName(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCurrencyCode(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount(ReinsuranceLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceLedgerDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate2(ReinsuranceLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCurrencyCode2(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs2(ReinsuranceLedgerDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs3(ReinsuranceLedgerDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName2(ReinsuranceLedgerDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
