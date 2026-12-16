/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageVesselValidator - generated from the policy administration domain model; maintained by hand since 2007-05-24.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts storage vessel for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-05-24
 */
@Component
public class StorageVesselValidator {

    public List<String> validate(StorageVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkStorageRef(dto, errors);
        checkLineCount(dto, errors);
        checkCargoClass(dto, errors);
        checkGrossAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkTaxAmount(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkVesselNo(StorageVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageVesselDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(StorageVesselDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCargoClass(StorageVesselDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount(StorageVesselDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef(StorageVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCountryCode(StorageVesselDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPriority(StorageVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(StorageVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkDeductibleAmount(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkTaxAmount(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLienFlag(StorageVesselDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority2(StorageVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount2(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkStorageRef2(StorageVesselDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(StorageVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority3(StorageVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass2(StorageVesselDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkVoyageRef2(StorageVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
