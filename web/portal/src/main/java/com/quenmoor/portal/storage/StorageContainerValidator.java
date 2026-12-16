/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageContainerValidator - generated from the policy administration domain model; maintained by hand since 1994-06-16.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses storage container when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2006-04-22
 */
@Component
public class StorageContainerValidator {

    public List<String> validate(StorageContainerDto dto) {
        List<String> errors = new ArrayList<>();
        checkContainerNo(dto, errors);
        checkStorageRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkCreatedBy(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVesselName(dto, errors);
        checkPerilCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkReserveAmount(dto, errors);
        checkRatePct(dto, errors);
        checkRemarks(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkContainerNo(StorageContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageContainerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkExpiryDate(StorageContainerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedBy(StorageContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(StorageContainerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName(StorageContainerDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPerilCode(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkGrossWeightKg(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkReserveAmount(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRemarks(StorageContainerDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTreatyRef(StorageContainerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVesselName2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPerilCode2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkReserveAmount2(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRemarks2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPerilCode3(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContainerNo2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPerilCode4(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkReserveAmount4(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate2(StorageContainerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCreatedBy3(StorageContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(StorageContainerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount5(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerNo3(StorageContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate3(StorageContainerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPerilCode5(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct2(StorageContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStorageRef2(StorageContainerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkTreatyRef3(StorageContainerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef4(StorageContainerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContainerNo4(StorageContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkPerilCode6(StorageContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
