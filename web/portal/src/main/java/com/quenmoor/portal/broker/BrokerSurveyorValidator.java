/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerSurveyorValidator - generated from the policy administration domain model; maintained by hand since 2009-08-22.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches broker surveyor when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2008-01-27
 */
@Component
public class BrokerSurveyorValidator {

    public List<String> validate(BrokerSurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkRatePct(dto, errors);
        checkCountryCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkRemarks(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(BrokerSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct(BrokerSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCountryCode(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCancelledFlag(BrokerSurveyorDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTaxAmount(BrokerSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSumInsured(BrokerSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSurveyorRef(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPerilCode(BrokerSurveyorDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
