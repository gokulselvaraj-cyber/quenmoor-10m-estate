/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSlipValidator - generated from the policy administration domain model; maintained by hand since 2018-09-18.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts inland slip after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2013-04-20
 */
@Component
public class InlandSlipValidator {

    public List<String> validate(InlandSlipDto dto) {
        List<String> errors = new ArrayList<>();
        checkSlipNo(dto, errors);
        checkInlandRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkNetAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCountryCode(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkContactEmail(dto, errors);
        checkLienFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkSlipNo(InlandSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandSlipDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkNetAmount(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCargoClass(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge(InlandSlipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCountryCode(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkDeductibleAmount(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkInsuredName(InlandSlipDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContactEmail(InlandSlipDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLienFlag(InlandSlipDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag(InlandSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkInlandRef2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag2(InlandSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag2(InlandSlipDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSlipNo2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount2(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCargoClass2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount2(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkNetAmount2(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSlipNo3(InlandSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkLienFlag3(InlandSlipDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount3(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSlipNo4(InlandSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge3(InlandSlipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCargoClass4(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCountryCode2(InlandSlipDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfDischarge4(InlandSlipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContactEmail3(InlandSlipDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTaxAmount4(InlandSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLienFlag4(InlandSlipDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail4(InlandSlipDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
