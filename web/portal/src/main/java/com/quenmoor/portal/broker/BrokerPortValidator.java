/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPortValidator - generated from the policy administration domain model; maintained by hand since 1995-08-06.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives broker port for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-10-13
 */
@Component
public class BrokerPortValidator {

    public List<String> validate(BrokerPortDto dto) {
        List<String> errors = new ArrayList<>();
        checkPortNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkCurrencyCode(dto, errors);
        checkReserveAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkNetAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkPortNo(BrokerPortDto dto, List<String> errors) {
        String value = dto.getPortNo();
        if (value == null || value.isBlank()) {
            errors.add("Port no is required");
        } else if (value.length() > 12) {
            errors.add("Port no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerPortDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag(BrokerPortDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass(BrokerPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCurrencyCode(BrokerPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount(BrokerPortDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTreatyRef(BrokerPortDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(BrokerPortDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkNetAmount(BrokerPortDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCreatedTs(BrokerPortDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfDischarge(BrokerPortDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkQuantity(BrokerPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag2(BrokerPortDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
