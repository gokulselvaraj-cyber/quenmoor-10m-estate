/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceExposureValidator - generated from the policy administration domain model; maintained by hand since 2022-04-17.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance exposure so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2025-06-20
 */
@Component
public class ReinsuranceExposureValidator {

    public List<String> validate(ReinsuranceExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkContactEmail(dto, errors);
        checkPerilCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkExposureNo(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate(ReinsuranceExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContactEmail(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPerilCode(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceExposureDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCurrencyCode(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSurveyorRef(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRatePct(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSettlementDate2(ReinsuranceExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkDeductibleAmount2(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag2(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCancelledFlag2(ReinsuranceExposureDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkRatePct2(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSurveyorRef2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount2(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSurveyorRef3(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef4(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkExposureNo2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag3(ReinsuranceExposureDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount4(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct3(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag3(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag5(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct4(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag6(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCancelledFlag4(ReinsuranceExposureDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPerilCode2(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSettlementDate3(ReinsuranceExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSurveyorRef5(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkExposureNo3(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkRatePct5(ReinsuranceExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag7(ReinsuranceExposureDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail3(ReinsuranceExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
