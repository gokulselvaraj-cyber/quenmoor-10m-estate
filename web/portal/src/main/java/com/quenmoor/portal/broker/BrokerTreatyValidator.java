/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerTreatyValidator - generated from the policy administration domain model; maintained by hand since 2016-11-24.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses broker treaty for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2016-08-02
 */
@Component
public class BrokerTreatyValidator {

    public List<String> validate(BrokerTreatyDto dto) {
        List<String> errors = new ArrayList<>();
        checkTreatyNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkLineCount(dto, errors);
        checkPriority(dto, errors);
        checkLienFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkVesselName(dto, errors);
        checkQuantity(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkTreatyNo(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(BrokerTreatyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount(BrokerTreatyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority(BrokerTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag(BrokerTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount(BrokerTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkVesselName(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkQuantity(BrokerTreatyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag(BrokerTreatyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured(BrokerTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag2(BrokerTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyNo2(BrokerTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(BrokerTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity2(BrokerTreatyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
