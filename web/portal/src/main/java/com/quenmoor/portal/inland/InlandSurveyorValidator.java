/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSurveyorValidator - generated from the policy administration domain model; maintained by hand since 2004-07-08.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on inland surveyor before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2012-06-17
 */
@Component
public class InlandSurveyorValidator {

    public List<String> validate(InlandSurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkInlandRef(dto, errors);
        checkLienFlag(dto, errors);
        checkQuantity(dto, errors);
        checkInsuredName(dto, errors);
        checkBrokerRef(dto, errors);
        checkRemarks(dto, errors);
        checkTreatyRef(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag(InlandSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity(InlandSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInsuredName(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkBrokerRef(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRemarks(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTreatyRef(InlandSurveyorDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(InlandSurveyorDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag2(InlandSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
