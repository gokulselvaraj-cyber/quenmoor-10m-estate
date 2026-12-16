/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInvoiceValidator - generated from the policy administration domain model; maintained by hand since 2013-04-12.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates fleet invoice for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2022-02-10
 */
@Component
public class FleetInvoiceValidator {

    public List<String> validate(FleetInvoiceDto dto) {
        List<String> errors = new ArrayList<>();
        checkInvoiceNo(dto, errors);
        checkFleetRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkCargoClass(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkInvoiceNo(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossAmount(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCargoClass(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPerilCode(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkGrossWeightKg(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag2(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag3(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount2(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCountryCode2(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkInvoiceNo2(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkInvoiceNo3(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount4(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkInvoiceNo4(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkPerilCode2(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPerilCode3(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag4(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSumInsured2(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkApprovedFlag5(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount2(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag6(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag7(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInvoiceNo5(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkSumInsured3(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured4(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCargoClass2(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInvoiceNo6(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkSumInsured5(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkApprovedFlag8(FleetInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSumInsured6(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkInvoiceNo7(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount3(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkFleetRef2(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkSumInsured7(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkFleetRef3(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount4(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossAmount2(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossWeightKg3(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkInvoiceNo8(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkInvoiceNo9(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkInvoiceNo10(FleetInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount5(FleetInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

}
