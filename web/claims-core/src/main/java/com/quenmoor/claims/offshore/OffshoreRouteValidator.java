/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRouteValidator - generated from the policy administration domain model; maintained by hand since 1998-06-02.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts offshore route once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2002-09-13
 */
@Component
public class OffshoreRouteValidator {

    public List<String> validate(OffshoreRouteDto dto) {
        List<String> errors = new ArrayList<>();
        checkRouteNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCurrencyCode(dto, errors);
        checkStatusCode(dto, errors);
        checkLineCount(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkRouteNo(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount(OffshoreRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag(OffshoreRouteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount(OffshoreRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkGrossWeightKg(OffshoreRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCurrencyCode(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStatusCode(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkQuantity(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkNetAmount2(OffshoreRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkQuantity2(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount2(OffshoreRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkOffshoreRef2(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkRouteNo2(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLienFlag2(OffshoreRouteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount2(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkQuantity3(OffshoreRouteDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRouteNo3(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkRouteNo4(OffshoreRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

}
