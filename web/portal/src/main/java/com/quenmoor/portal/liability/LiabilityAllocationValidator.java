/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAllocationValidator - generated from the policy administration domain model; maintained by hand since 2025-09-15.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags liability allocation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2019-01-16
 */
@Component
public class LiabilityAllocationValidator {

    public List<String> validate(LiabilityAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkBrokerRef(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkLienFlag(dto, errors);
        checkExpiryDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkAllocationNo(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(LiabilityAllocationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkBrokerRef(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkQuantity(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLienFlag(LiabilityAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExpiryDate(LiabilityAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVoyageRef(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContainerCount(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef2(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge2(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkQuantity2(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity3(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity4(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContainerCount2(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLiabilityRef2(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef3(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkAllocationNo2(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkAllocationNo3(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkContainerCount3(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLienFlag2(LiabilityAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount4(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs2(LiabilityAllocationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef3(LiabilityAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(LiabilityAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag3(LiabilityAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount5(LiabilityAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkExpiryDate3(LiabilityAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkExpiryDate4(LiabilityAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
