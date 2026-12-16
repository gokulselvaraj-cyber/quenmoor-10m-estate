/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAllocationValidator - generated from the policy administration domain model; maintained by hand since 2016-06-18.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2024-01-04
 */
@Component
public class BrokerAllocationValidator {

    public List<String> validate(BrokerAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkSurveyorRef(dto, errors);
        checkNetAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPriority(dto, errors);
        checkCreatedBy(dto, errors);
        checkContactEmail(dto, errors);
        checkCargoClass(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkAllocationNo(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(BrokerAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSurveyorRef(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkNetAmount(BrokerAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCreatedTs(BrokerAllocationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority(BrokerAllocationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedBy(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkContactEmail(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCargoClass(BrokerAllocationDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContainerCount(BrokerAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
