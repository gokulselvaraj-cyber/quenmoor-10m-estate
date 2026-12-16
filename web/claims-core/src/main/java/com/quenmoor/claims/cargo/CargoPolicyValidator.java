/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPolicyValidator - generated from the policy administration domain model; maintained by hand since 2001-03-15.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles cargo policy when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2007-02-07
 */
@Component
public class CargoPolicyValidator {

    public List<String> validate(CargoPolicyDto dto) {
        List<String> errors = new ArrayList<>();
        checkPolicyNo(dto, errors);
        checkCargoRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossAmount(dto, errors);
        checkSettlementDate(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkPolicyNo(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(CargoPolicyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfLoading(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossAmount(CargoPolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSettlementDate(CargoPolicyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPortOfDischarge(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(CargoPolicyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCurrencyCode(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLienFlag(CargoPolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate2(CargoPolicyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkLienFlag2(CargoPolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(CargoPolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoRef2(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading2(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode2(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs2(CargoPolicyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoRef3(CargoPolicyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

}
