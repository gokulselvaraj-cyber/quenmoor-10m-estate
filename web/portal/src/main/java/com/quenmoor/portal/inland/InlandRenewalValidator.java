/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRenewalValidator - generated from the policy administration domain model; maintained by hand since 2020-11-17.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags inland renewal for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2020-04-25
 */
@Component
public class InlandRenewalValidator {

    public List<String> validate(InlandRenewalDto dto) {
        List<String> errors = new ArrayList<>();
        checkRenewalNo(dto, errors);
        checkInlandRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkRemarks(dto, errors);
        checkPerilCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkSumInsured(dto, errors);
        checkTaxAmount(dto, errors);
        checkCreatedBy(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkInsuredName(dto, errors);
        return errors;
    }

    private void checkRenewalNo(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRemarks(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPerilCode(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkBrokerRef(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSumInsured(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTaxAmount(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedBy(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs(InlandRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag(InlandRenewalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkInsuredName(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInlandRef2(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName2(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkDeductibleAmount2(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSumInsured2(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks2(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRenewalNo2(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(InlandRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRemarks3(InlandRenewalDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs2(InlandRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag2(InlandRenewalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
