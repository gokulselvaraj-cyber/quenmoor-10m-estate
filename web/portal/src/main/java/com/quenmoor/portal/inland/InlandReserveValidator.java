/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReserveValidator - generated from the policy administration domain model; maintained by hand since 1998-09-28.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles inland reserve for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-03-14
 */
@Component
public class InlandReserveValidator {

    public List<String> validate(InlandReserveDto dto) {
        List<String> errors = new ArrayList<>();
        checkReserveNo(dto, errors);
        checkInlandRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPriority(dto, errors);
        checkVesselName(dto, errors);
        checkExpiryDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTreatyRef(dto, errors);
        checkStatusCode(dto, errors);
        checkSumInsured(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkReserveNo(InlandReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandReserveDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkQuantity(InlandReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag(InlandReserveDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPriority(InlandReserveDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName(InlandReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkExpiryDate(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTaxAmount(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfLoading(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTreatyRef(InlandReserveDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(InlandReserveDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPerilCode(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPriority2(InlandReserveDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs2(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInlandRef2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity2(InlandReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStatusCode2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag2(InlandReserveDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkUpdatedTs3(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs4(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode3(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount2(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInlandRef3(InlandReserveDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkPriority3(InlandReserveDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTaxAmount3(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkExpiryDate3(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSumInsured2(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkUpdatedTs5(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTaxAmount4(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkExpiryDate4(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkExpiryDate5(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTreatyRef2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate6(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkUpdatedTs6(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode4(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs7(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured3(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTaxAmount5(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount6(InlandReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkReserveNo2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs8(InlandReserveDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate7(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkInlandRef4(InlandReserveDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate8(InlandReserveDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPriority4(InlandReserveDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfLoading2(InlandReserveDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

}
