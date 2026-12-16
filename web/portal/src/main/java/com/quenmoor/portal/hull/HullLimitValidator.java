/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullLimitValidator - generated from the policy administration domain model; maintained by hand since 2003-05-18.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves hull limit before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-03-27
 */
@Component
public class HullLimitValidator {

    public List<String> validate(HullLimitDto dto) {
        List<String> errors = new ArrayList<>();
        checkLimitNo(dto, errors);
        checkHullRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        checkStatusCode(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSumInsured(dto, errors);
        checkCountryCode(dto, errors);
        checkInsuredName(dto, errors);
        checkContainerCount(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkLimitNo(HullLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullLimitDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(HullLimitDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy(HullLimitDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatusCode(HullLimitDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag(HullLimitDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading(HullLimitDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate(HullLimitDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSumInsured(HullLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCountryCode(HullLimitDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkInsuredName(HullLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContainerCount(HullLimitDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContactEmail(HullLimitDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfLoading2(HullLimitDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContactEmail2(HullLimitDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCreatedBy2(HullLimitDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(HullLimitDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs2(HullLimitDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContainerCount2(HullLimitDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkInsuredName2(HullLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
