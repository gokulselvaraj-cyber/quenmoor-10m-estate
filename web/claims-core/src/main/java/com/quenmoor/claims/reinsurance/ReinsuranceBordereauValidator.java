/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceBordereauValidator - generated from the policy administration domain model; maintained by hand since 2002-08-10.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts reinsurance bordereau before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2019-08-01
 */
@Component
public class ReinsuranceBordereauValidator {

    public List<String> validate(ReinsuranceBordereauDto dto) {
        List<String> errors = new ArrayList<>();
        checkBordereauNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkInsuredName(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkTaxAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkSumInsured(dto, errors);
        checkStatusCode(dto, errors);
        return errors;
    }

    private void checkBordereauNo(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkTaxAmount(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossAmount(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfLoading(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSumInsured(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkGrossAmount2(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCancelledFlag2(ReinsuranceBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedBy2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag3(ReinsuranceBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossAmount3(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfLoading2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef4(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkBordereauNo2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag4(ReinsuranceBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossAmount4(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured2(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossAmount5(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkBordereauNo3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCancelledFlag5(ReinsuranceBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedBy3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef5(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkBordereauNo4(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount4(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossAmount6(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured3(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode3(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured4(ReinsuranceBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPortOfLoading4(ReinsuranceBordereauDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
