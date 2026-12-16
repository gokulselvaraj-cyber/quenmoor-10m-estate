/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRecoveryValidator - generated from the policy administration domain model; maintained by hand since 2006-10-06.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads hull recovery when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2017-06-23
 */
@Component
public class HullRecoveryValidator {

    public List<String> validate(HullRecoveryDto dto) {
        List<String> errors = new ArrayList<>();
        checkRecoveryNo(dto, errors);
        checkHullRef(dto, errors);
        checkStatusCode(dto, errors);
        checkPerilCode(dto, errors);
        checkRatePct(dto, errors);
        checkCountryCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPriority(dto, errors);
        checkSumInsured(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkRecoveryNo(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct(HullRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCountryCode(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCurrencyCode(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority(HullRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkSumInsured(HullRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag(HullRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSurveyorRef2(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkHullRef2(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(HullRecoveryDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
