/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCancellationValidator - generated from the policy administration domain model; maintained by hand since 2004-09-04.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives reinsurance cancellation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2012-01-15
 */
@Component
public class ReinsuranceCancellationValidator {

    public List<String> validate(ReinsuranceCancellationDto dto) {
        List<String> errors = new ArrayList<>();
        checkCancellationNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkContactEmail(dto, errors);
        checkUpdatedTs(dto, errors);
        checkStatusCode(dto, errors);
        checkQuantity(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkSumInsured(dto, errors);
        checkSurveyorRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkCancellationNo(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCancellationNo();
        if (value == null || value.isBlank()) {
            errors.add("Cancellation no is required");
        } else if (value.length() > 12) {
            errors.add("Cancellation no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkContactEmail(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceCancellationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkStatusCode(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkQuantity(ReinsuranceCancellationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossWeightKg(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCurrencyCode(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSumInsured(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(ReinsuranceCancellationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag2(ReinsuranceCancellationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag3(ReinsuranceCancellationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail2(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancellationNo2(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCancellationNo();
        if (value == null || value.isBlank()) {
            errors.add("Cancellation no is required");
        } else if (value.length() > 12) {
            errors.add("Cancellation no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef2(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkQuantity2(ReinsuranceCancellationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkReserveAmount2(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured2(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancellationNo3(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCancellationNo();
        if (value == null || value.isBlank()) {
            errors.add("Cancellation no is required");
        } else if (value.length() > 12) {
            errors.add("Cancellation no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkReserveAmount3(ReinsuranceCancellationDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCurrencyCode2(ReinsuranceCancellationDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
