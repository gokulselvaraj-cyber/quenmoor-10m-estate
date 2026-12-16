/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceManifestValidator - generated from the policy administration domain model; maintained by hand since 2009-08-19.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives reinsurance manifest when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2005-06-14
 */
@Component
public class ReinsuranceManifestValidator {

    public List<String> validate(ReinsuranceManifestDto dto) {
        List<String> errors = new ArrayList<>();
        checkManifestNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkContactEmail(dto, errors);
        checkPriority(dto, errors);
        checkSumInsured(dto, errors);
        checkSettlementDate(dto, errors);
        checkGrossAmount(dto, errors);
        checkVesselName(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkManifestNo(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkContactEmail(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPriority(ReinsuranceManifestDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkSumInsured(ReinsuranceManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSettlementDate(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossAmount(ReinsuranceManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVesselName(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured2(ReinsuranceManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail2(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkManifestNo2(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkContactEmail3(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail4(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName2(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPriority2(ReinsuranceManifestDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate2(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContactEmail5(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag2(ReinsuranceManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured3(ReinsuranceManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail6(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSettlementDate3(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkManifestNo3(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getManifestNo();
        if (value == null || value.isBlank()) {
            errors.add("Manifest no is required");
        } else if (value.length() > 12) {
            errors.add("Manifest no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount2(ReinsuranceManifestDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSettlementDate4(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate5(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkVesselName3(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSettlementDate6(ReinsuranceManifestDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCancelledFlag3(ReinsuranceManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag4(ReinsuranceManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContactEmail7(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag5(ReinsuranceManifestDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVesselName4(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVesselName5(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContactEmail8(ReinsuranceManifestDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
