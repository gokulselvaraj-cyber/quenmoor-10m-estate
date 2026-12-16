/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPaymentValidator - generated from the policy administration domain model; maintained by hand since 2025-04-03.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts fleet payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1999-12-16
 */
@Component
public class FleetPaymentValidator {

    public List<String> validate(FleetPaymentDto dto) {
        List<String> errors = new ArrayList<>();
        checkPaymentNo(dto, errors);
        checkFleetRef(dto, errors);
        checkLienFlag(dto, errors);
        checkLineCount(dto, errors);
        checkPerilCode(dto, errors);
        checkTreatyRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkPaymentNo(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag(FleetPaymentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount(FleetPaymentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPerilCode(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTreatyRef(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount(FleetPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount(FleetPaymentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag(FleetPaymentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkEffectiveDate(FleetPaymentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCancelledFlag(FleetPaymentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoClass(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag2(FleetPaymentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount2(FleetPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag3(FleetPaymentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag2(FleetPaymentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPaymentNo2(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkPaymentNo3(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount3(FleetPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount2(FleetPaymentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode2(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPaymentNo4(FleetPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

}
