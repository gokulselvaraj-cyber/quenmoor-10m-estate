/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceTreatyValidator - generated from the policy administration domain model; maintained by hand since 2014-10-20.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches reinsurance treaty before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2018-07-10
 */
@Component
public class ReinsuranceTreatyValidator {

    public List<String> validate(ReinsuranceTreatyDto dto) {
        List<String> errors = new ArrayList<>();
        checkTreatyNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCargoClass(dto, errors);
        checkPerilCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkLineCount(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkRatePct(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkTreatyNo(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPerilCode(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSurveyorRef(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(ReinsuranceTreatyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRemarks(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(ReinsuranceTreatyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCurrencyCode(ReinsuranceTreatyDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRatePct(ReinsuranceTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTaxAmount(ReinsuranceTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
