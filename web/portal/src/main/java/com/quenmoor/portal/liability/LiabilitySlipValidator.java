/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySlipValidator - generated from the policy administration domain model; maintained by hand since 2006-12-20.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches liability slip for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-10-19
 */
@Component
public class LiabilitySlipValidator {

    public List<String> validate(LiabilitySlipDto dto) {
        List<String> errors = new ArrayList<>();
        checkSlipNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkExpiryDate(dto, errors);
        checkRatePct(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkCreatedBy(dto, errors);
        checkUpdatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkLineCount(dto, errors);
        checkInsuredName(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkSlipNo(LiabilitySlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilitySlipDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount(LiabilitySlipDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate(LiabilitySlipDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkRatePct(LiabilitySlipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag(LiabilitySlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag(LiabilitySlipDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedBy(LiabilitySlipDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(LiabilitySlipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount(LiabilitySlipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount(LiabilitySlipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkInsuredName(LiabilitySlipDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkEffectiveDate(LiabilitySlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct2(LiabilitySlipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkApprovedFlag2(LiabilitySlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSlipNo2(LiabilitySlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

}
