/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandContainerValidator - generated from the policy administration domain model; maintained by hand since 2009-05-06.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts inland container so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2010-07-01
 */
@Component
public class InlandContainerValidator {

    public List<String> validate(InlandContainerDto dto) {
        List<String> errors = new ArrayList<>();
        checkContainerNo(dto, errors);
        checkInlandRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkGrossAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkPriority(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkContainerNo(InlandContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandContainerDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass(InlandContainerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs(InlandContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority(InlandContainerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCancelledFlag(InlandContainerDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedTs2(InlandContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount2(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef2(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass2(InlandContainerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInlandRef2(InlandContainerDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount3(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount4(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkInlandRef3(InlandContainerDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag2(InlandContainerDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPriority2(InlandContainerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkInlandRef4(InlandContainerDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkPriority3(InlandContainerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVoyageRef3(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass3(InlandContainerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount2(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPriority4(InlandContainerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVoyageRef4(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount5(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef5(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount6(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs3(InlandContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoClass4(InlandContainerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInlandRef5(InlandContainerDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag3(InlandContainerDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVoyageRef6(InlandContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag4(InlandContainerDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPriority5(InlandContainerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkDeductibleAmount7(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag5(InlandContainerDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerNo2(InlandContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs4(InlandContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossAmount3(InlandContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

}
