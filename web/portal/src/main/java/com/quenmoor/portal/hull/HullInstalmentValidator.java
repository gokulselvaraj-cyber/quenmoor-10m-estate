/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2008-03-07.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives hull instalment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-08-24
 */
@Component
public class HullInstalmentValidator {

    public List<String> validate(HullInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkHullRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTreatyRef(dto, errors);
        checkLineCount(dto, errors);
        checkExpiryDate(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(HullInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCountryCode(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkDeductibleAmount(HullInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfLoading(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTreatyRef(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(HullInstalmentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkExpiryDate(HullInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCancelledFlag2(HullInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLineCount2(HullInstalmentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTreatyRef2(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkInstalmentNo2(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag3(HullInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTreatyRef3(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag4(HullInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkHullRef2(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading2(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkInstalmentNo3(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading3(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCountryCode2(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLineCount3(HullInstalmentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCancelledFlag5(HullInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInstalmentNo4(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(HullInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkHullRef3(HullInstalmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

}
