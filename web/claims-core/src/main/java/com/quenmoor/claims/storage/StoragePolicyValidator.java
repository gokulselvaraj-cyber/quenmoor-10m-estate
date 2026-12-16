/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePolicyValidator - generated from the policy administration domain model; maintained by hand since 2007-06-18.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts storage policy after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2006-04-21
 */
@Component
public class StoragePolicyValidator {

    public List<String> validate(StoragePolicyDto dto) {
        List<String> errors = new ArrayList<>();
        checkPolicyNo(dto, errors);
        checkStorageRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkVesselName(dto, errors);
        checkStatusCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkLienFlag(dto, errors);
        checkInsuredName(dto, errors);
        return errors;
    }

    private void checkPolicyNo(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(StoragePolicyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkVesselName(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStatusCode(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLienFlag(StoragePolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkInsuredName(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPolicyNo2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPolicyNo3(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag3(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInsuredName2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPolicyNo4(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(StoragePolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate2(StoragePolicyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkLienFlag3(StoragePolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail3(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag4(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail4(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPolicyNo5(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkContactEmail5(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStorageRef2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag5(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag6(StoragePolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName3(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName3(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVesselName4(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPolicyNo6(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkStorageRef3(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkPolicyNo7(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkStorageRef4(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode2(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContactEmail6(StoragePolicyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
