/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceReferralValidator - generated from the policy administration domain model; maintained by hand since 2024-09-20.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance referral when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1996-07-01
 */
@Component
public class ReinsuranceReferralValidator {

    public List<String> validate(ReinsuranceReferralDto dto) {
        List<String> errors = new ArrayList<>();
        checkReferralNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkStatusCode(dto, errors);
        checkSumInsured(dto, errors);
        checkLienFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkTreatyRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLineCount(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkReferralNo(ReinsuranceReferralDto dto, List<String> errors) {
        String value = dto.getReferralNo();
        if (value == null || value.isBlank()) {
            errors.add("Referral no is required");
        } else if (value.length() > 12) {
            errors.add("Referral no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceReferralDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(ReinsuranceReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkStatusCode(ReinsuranceReferralDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured(ReinsuranceReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceReferralDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate(ReinsuranceReferralDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTreatyRef(ReinsuranceReferralDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(ReinsuranceReferralDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceReferralDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLineCount(ReinsuranceReferralDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkExpiryDate(ReinsuranceReferralDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
