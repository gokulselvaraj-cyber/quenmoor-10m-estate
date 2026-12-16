/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2019-11-10.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves offshore instalment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2024-06-20
 */
@Component
public class OffshoreInstalmentValidator {

    public List<String> validate(OffshoreInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkInsuredName(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkQuantity(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVoyageRef(dto, errors);
        checkContactEmail(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkInsuredName(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs(OffshoreInstalmentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs(OffshoreInstalmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity(OffshoreInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossWeightKg(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVoyageRef(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkContactEmail(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkGrossAmount(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(OffshoreInstalmentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag2(OffshoreInstalmentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInstalmentNo2(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(OffshoreInstalmentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef2(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef3(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkInstalmentNo3(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(OffshoreInstalmentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVoyageRef4(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkContactEmail2(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkQuantity2(OffshoreInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInstalmentNo4(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkQuantity3(OffshoreInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkApprovedFlag4(OffshoreInstalmentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount2(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkUpdatedTs3(OffshoreInstalmentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossWeightKg2(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuantity4(OffshoreInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInsuredName2(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkReserveAmount3(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag5(OffshoreInstalmentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail3(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail4(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkOffshoreRef4(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs4(OffshoreInstalmentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkQuantity5(OffshoreInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInstalmentNo5(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg3(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs2(OffshoreInstalmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount4(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount5(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkGrossAmount2(OffshoreInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageRef5(OffshoreInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
