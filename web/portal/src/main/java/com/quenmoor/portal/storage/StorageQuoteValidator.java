/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageQuoteValidator - generated from the policy administration domain model; maintained by hand since 1994-02-03.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves storage quote when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2020-08-11
 */
@Component
public class StorageQuoteValidator {

    public List<String> validate(StorageQuoteDto dto) {
        List<String> errors = new ArrayList<>();
        checkQuoteNo(dto, errors);
        checkStorageRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkSurveyorRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkQuoteNo(StorageQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageQuoteDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs(StorageQuoteDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSurveyorRef(StorageQuoteDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(StorageQuoteDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef(StorageQuoteDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedBy(StorageQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(StorageQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag(StorageQuoteDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount2(StorageQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

}
