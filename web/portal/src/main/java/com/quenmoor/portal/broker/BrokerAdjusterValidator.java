/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2021-12-25.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates broker adjuster before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2018-09-28
 */
@Component
public class BrokerAdjusterValidator {

    public List<String> validate(BrokerAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkStatusCode(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPerilCode(dto, errors);
        checkQuantity(dto, errors);
        checkSurveyorRef(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(BrokerAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStatusCode(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLienFlag(BrokerAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkDeductibleAmount(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag(BrokerAdjusterDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPerilCode(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkQuantity(BrokerAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSurveyorRef(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossAmount2(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkStatusCode2(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLienFlag2(BrokerAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(BrokerAdjusterDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPerilCode2(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount3(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag2(BrokerAdjusterDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkStatusCode3(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossAmount3(BrokerAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkBrokerRef2(BrokerAdjusterDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

}
