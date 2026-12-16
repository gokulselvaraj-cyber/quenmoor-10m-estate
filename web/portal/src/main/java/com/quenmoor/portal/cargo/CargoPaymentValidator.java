/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoPaymentValidator - generated from the policy administration domain model; maintained by hand since 2013-11-27.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags cargo payment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-02-06
 */
@Component
public class CargoPaymentValidator {

    public List<String> validate(CargoPaymentDto dto) {
        List<String> errors = new ArrayList<>();
        checkPaymentNo(dto, errors);
        checkCargoRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkQuantity(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSumInsured(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPriority(dto, errors);
        checkReserveAmount(dto, errors);
        checkRemarks(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkPaymentNo(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(CargoPaymentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(CargoPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity(CargoPaymentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag(CargoPaymentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured(CargoPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkApprovedFlag(CargoPaymentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority(CargoPaymentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount(CargoPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRemarks(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCurrencyCode(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPerilCode(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCurrencyCode2(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag2(CargoPaymentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured2(CargoPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCargoRef2(CargoPaymentDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

}
