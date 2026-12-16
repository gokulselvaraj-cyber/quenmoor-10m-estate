/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInspectionValidator - generated from the policy administration domain model; maintained by hand since 2016-12-09.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts offshore inspection for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2006-12-15
 */
@Component
public class OffshoreInspectionValidator {

    public List<String> validate(OffshoreInspectionDto dto) {
        List<String> errors = new ArrayList<>();
        checkInspectionNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkStatusCode(dto, errors);
        checkLineCount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCountryCode(dto, errors);
        checkNetAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkQuantity(dto, errors);
        checkPortOfDischarge(dto, errors);
        return errors;
    }

    private void checkInspectionNo(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkLineCount(OffshoreInspectionDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfLoading(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCountryCode(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkNetAmount(OffshoreInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkInsuredName(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs(OffshoreInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(OffshoreInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag(OffshoreInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity(OffshoreInspectionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPortOfDischarge(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkInsuredName2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInsuredName3(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCountryCode2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs2(OffshoreInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInspectionNo2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkNetAmount2(OffshoreInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPortOfLoading2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag2(OffshoreInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode3(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName4(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity2(OffshoreInspectionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInspectionNo3(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkCountryCode4(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkDeductibleAmount2(OffshoreInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag3(OffshoreInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(OffshoreInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCreatedTs3(OffshoreInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInsuredName5(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInsuredName6(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPortOfDischarge2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkOffshoreRef4(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkOffshoreRef5(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode2(OffshoreInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
