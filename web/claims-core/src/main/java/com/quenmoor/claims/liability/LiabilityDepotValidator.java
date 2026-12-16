/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityDepotValidator - generated from the policy administration domain model; maintained by hand since 2009-12-27.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles liability depot when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1995-08-03
 */
@Component
public class LiabilityDepotValidator {

    public List<String> validate(LiabilityDepotDto dto) {
        List<String> errors = new ArrayList<>();
        checkDepotNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkContactEmail(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkPerilCode(dto, errors);
        checkExpiryDate(dto, errors);
        checkEffectiveDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkDepotNo(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCurrencyCode(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPerilCode(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkExpiryDate(LiabilityDepotDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate(LiabilityDepotDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs(LiabilityDepotDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount(LiabilityDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured(LiabilityDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail2(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLiabilityRef2(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkSumInsured2(LiabilityDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCurrencyCode3(LiabilityDepotDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
