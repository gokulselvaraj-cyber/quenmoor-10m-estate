/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreExposureValidator - generated from the policy administration domain model; maintained by hand since 2024-03-13.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts offshore exposure before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1994-08-25
 */
@Component
public class OffshoreExposureValidator {

    public List<String> validate(OffshoreExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkSumInsured(dto, errors);
        checkPerilCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkPriority(dto, errors);
        checkTaxAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkExposureNo(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(OffshoreExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPerilCode(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPriority(OffshoreExposureDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTaxAmount(OffshoreExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContactEmail(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCurrencyCode(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkExposureNo2(OffshoreExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

}
