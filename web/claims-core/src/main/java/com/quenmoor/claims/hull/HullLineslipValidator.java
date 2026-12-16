/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLineslipValidator - generated from the policy administration domain model; maintained by hand since 2019-11-11.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull lineslip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2006-07-18
 */
@Component
public class HullLineslipValidator {

    public List<String> validate(HullLineslipDto dto) {
        List<String> errors = new ArrayList<>();
        checkLineslipNo(dto, errors);
        checkHullRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkSumInsured(dto, errors);
        checkReserveAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkLineslipNo(HullLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullLineslipDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount(HullLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfDischarge(HullLineslipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag(HullLineslipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCargoClass(HullLineslipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSumInsured(HullLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkReserveAmount(HullLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs(HullLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount(HullLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCurrencyCode(HullLineslipDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
