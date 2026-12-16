/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLedgerValidator - generated from the policy administration domain model; maintained by hand since 2020-07-02.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates storage ledger once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-10-17
 */
@Component
public class StorageLedgerValidator {

    public List<String> validate(StorageLedgerDto dto) {
        List<String> errors = new ArrayList<>();
        checkLedgerNo(dto, errors);
        checkStorageRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkBrokerRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkContainerCount(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkLedgerNo(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(StorageLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkApprovedFlag(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkBrokerRef(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSurveyorRef(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount(StorageLedgerDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfLoading(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContactEmail2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag2(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail3(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStorageRef2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkLedgerNo2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkContainerCount2(StorageLedgerDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLedgerNo3(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkLedgerNo4(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkLedgerNo5(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(StorageLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkStorageRef3(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkContainerCount3(StorageLedgerDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag3(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkExpiryDate3(StorageLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkApprovedFlag4(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLedgerNo6(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkLedgerNo7(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContactEmail4(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail5(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContainerCount4(StorageLedgerDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLedgerNo8(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate4(StorageLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkStorageRef4(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag5(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkExpiryDate5(StorageLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSurveyorRef2(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag6(StorageLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail6(StorageLedgerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
