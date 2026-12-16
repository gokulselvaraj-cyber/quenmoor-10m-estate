/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoStatementValidator - generated from the policy administration domain model; maintained by hand since 1997-04-26.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates cargo statement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-12-21
 */
@Component
public class CargoStatementValidator {

    public List<String> validate(CargoStatementDto dto) {
        List<String> errors = new ArrayList<>();
        checkStatementNo(dto, errors);
        checkCargoRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkStatementNo(CargoStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoStatementDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag(CargoStatementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode(CargoStatementDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfDischarge(CargoStatementDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(CargoStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity(CargoStatementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(CargoStatementDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCurrencyCode(CargoStatementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfDischarge2(CargoStatementDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(CargoStatementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedTs2(CargoStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity2(CargoStatementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
