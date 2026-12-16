/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPortValidator - generated from the policy administration domain model; maintained by hand since 2010-01-25.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads transit port for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2018-03-17
 */
@Component
public class TransitPortValidator {

    public List<String> validate(TransitPortDto dto) {
        List<String> errors = new ArrayList<>();
        checkPortNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCargoClass(dto, errors);
        checkCurrencyCode(dto, errors);
        checkSumInsured(dto, errors);
        checkQuantity(dto, errors);
        checkPriority(dto, errors);
        checkNetAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkPortNo(TransitPortDto dto, List<String> errors) {
        String value = dto.getPortNo();
        if (value == null || value.isBlank()) {
            errors.add("Port no is required");
        } else if (value.length() > 12) {
            errors.add("Port no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(TransitPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCurrencyCode(TransitPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkSumInsured(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkQuantity(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority(TransitPortDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkNetAmount(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkDeductibleAmount(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag(TransitPortDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTransitRef2(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkTransitRef3(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured2(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured3(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCurrencyCode2(TransitPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount2(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSumInsured4(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkQuantity2(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity3(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkNetAmount2(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkApprovedFlag2(TransitPortDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCargoClass2(TransitPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass3(TransitPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkQuantity4(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPortNo2(TransitPortDto dto, List<String> errors) {
        String value = dto.getPortNo();
        if (value == null || value.isBlank()) {
            errors.add("Port no is required");
        } else if (value.length() > 12) {
            errors.add("Port no must not exceed 12 characters");
        }
    }

    private void checkPriority2(TransitPortDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPriority3(TransitPortDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossWeightKg2(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTransitRef4(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkQuantity5(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity6(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTransitRef5(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkTransitRef6(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkPriority4(TransitPortDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCurrencyCode3(TransitPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkQuantity7(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTransitRef7(TransitPortDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount3(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode4(TransitPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCargoClass4(TransitPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkNetAmount3(TransitPortDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkApprovedFlag3(TransitPortDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity8(TransitPortDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
