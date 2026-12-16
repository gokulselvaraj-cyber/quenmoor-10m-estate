/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCommissionValidator - generated from the policy administration domain model; maintained by hand since 2001-09-24.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads marine commission once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-03-04
 */
@Component
public class MarineCommissionValidator {

    public List<String> validate(MarineCommissionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCommissionNo(dto, errors);
        checkMarineRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkStatusCode(dto, errors);
        checkNetAmount(dto, errors);
        checkRemarks(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkCountryCode(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkCommissionNo(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkPortOfDischarge(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkStatusCode(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkNetAmount(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRemarks(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkLienFlag(MarineCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCountryCode(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkSumInsured(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCommissionNo2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkCommissionNo3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkMarineRef2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkMarineRef3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkPortOfDischarge2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRemarks2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPortOfDischarge3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCommissionNo4(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRemarks3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCommissionNo5(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(MarineCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode3(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkNetAmount2(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkNetAmount3(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSumInsured2(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode4(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLienFlag3(MarineCommissionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount4(MarineCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCommissionNo6(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkStatusCode5(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContactEmail4(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode6(MarineCommissionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
