/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCurrencyValidator - generated from the policy administration domain model; maintained by hand since 2006-12-10.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on fleet currency for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2018-06-14
 */
@Component
public class FleetCurrencyValidator {

    public List<String> validate(FleetCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkFleetRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCreatedBy(dto, errors);
        checkStatusCode(dto, errors);
        checkTreatyRef(dto, errors);
        checkQuantity(dto, errors);
        checkLineCount(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(FleetCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(FleetCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag(FleetCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedBy(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatusCode(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTreatyRef(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkQuantity(FleetCurrencyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLineCount(FleetCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag(FleetCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount2(FleetCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs2(FleetCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkApprovedFlag2(FleetCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag3(FleetCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkStatusCode2(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs3(FleetCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs4(FleetCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTreatyRef2(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag4(FleetCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkFleetRef2(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef4(FleetCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

}
