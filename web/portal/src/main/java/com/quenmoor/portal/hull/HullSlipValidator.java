/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSlipValidator - generated from the policy administration domain model; maintained by hand since 2011-05-13.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull slip after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2002-09-25
 */
@Component
public class HullSlipValidator {

    public List<String> validate(HullSlipDto dto) {
        List<String> errors = new ArrayList<>();
        checkSlipNo(dto, errors);
        checkHullRef(dto, errors);
        checkPerilCode(dto, errors);
        checkLineCount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkGrossAmount(dto, errors);
        checkQuantity(dto, errors);
        checkRatePct(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCancelledFlag(dto, errors);
        checkTreatyRef(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkSlipNo(HullSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullSlipDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkPerilCode(HullSlipDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLineCount(HullSlipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag(HullSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount(HullSlipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossAmount(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkQuantity(HullSlipDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRatePct(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkGrossWeightKg(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCancelledFlag(HullSlipDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTreatyRef(HullSlipDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(HullSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg2(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag2(HullSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount2(HullSlipDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkEffectiveDate2(HullSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount2(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkRatePct2(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkContainerCount2(HullSlipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSlipNo2(HullSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(HullSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount3(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount3(HullSlipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContainerCount4(HullSlipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEffectiveDate4(HullSlipDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount4(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSlipNo3(HullSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkPerilCode2(HullSlipDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag3(HullSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSlipNo4(HullSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkPerilCode3(HullSlipDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct3(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSlipNo5(HullSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(HullSlipDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount5(HullSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

}
