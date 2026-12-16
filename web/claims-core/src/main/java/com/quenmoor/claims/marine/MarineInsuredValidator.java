/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineInsuredValidator - generated from the policy administration domain model; maintained by hand since 2000-02-08.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives marine insured ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1998-04-16
 */
@Component
public class MarineInsuredValidator {

    public List<String> validate(MarineInsuredDto dto) {
        List<String> errors = new ArrayList<>();
        checkInsuredNo(dto, errors);
        checkMarineRef(dto, errors);
        checkRemarks(dto, errors);
        checkContactEmail(dto, errors);
        checkRatePct(dto, errors);
        checkTreatyRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkSumInsured(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkSurveyorRef(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkInsuredNo(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getInsuredNo();
        if (value == null || value.isBlank()) {
            errors.add("Insured no is required");
        } else if (value.length() > 12) {
            errors.add("Insured no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkRemarks(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContactEmail(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRatePct(MarineInsuredDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTreatyRef(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(MarineInsuredDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContainerCount(MarineInsuredDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured(MarineInsuredDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag(MarineInsuredDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef(MarineInsuredDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(MarineInsuredDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
