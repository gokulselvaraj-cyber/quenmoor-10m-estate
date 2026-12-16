/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExcessValidator - generated from the policy administration domain model; maintained by hand since 1997-02-04.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates liability excess after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2010-04-16
 */
@Component
public class LiabilityExcessValidator {

    public List<String> validate(LiabilityExcessDto dto) {
        List<String> errors = new ArrayList<>();
        checkExcessNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkStatusCode(dto, errors);
        checkQuantity(dto, errors);
        checkCreatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkPriority(dto, errors);
        checkLienFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkExcessNo(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkQuantity(LiabilityExcessDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs(LiabilityExcessDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg(LiabilityExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPriority(LiabilityExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag(LiabilityExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount(LiabilityExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs(LiabilityExcessDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag2(LiabilityExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExcessNo2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(LiabilityExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkQuantity2(LiabilityExcessDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs2(LiabilityExcessDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority2(LiabilityExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs2(LiabilityExcessDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag3(LiabilityExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity3(LiabilityExcessDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag4(LiabilityExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount3(LiabilityExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs3(LiabilityExcessDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSurveyorRef2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag5(LiabilityExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedTs3(LiabilityExcessDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLiabilityRef2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkStatusCode3(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkStatusCode4(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs4(LiabilityExcessDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName2(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInsuredName3(LiabilityExcessDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
