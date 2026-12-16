/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityJournalValidator - generated from the policy administration domain model; maintained by hand since 1998-05-03.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates liability journal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2020-09-10
 */
@Component
public class LiabilityJournalValidator {

    public List<String> validate(LiabilityJournalDto dto) {
        List<String> errors = new ArrayList<>();
        checkJournalNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkVesselName(dto, errors);
        checkNetAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkCancelledFlag(dto, errors);
        checkTreatyRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkJournalNo(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkExpiryDate(LiabilityJournalDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVesselName(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkNetAmount(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContactEmail(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag(LiabilityJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTreatyRef(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount2(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContactEmail2(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkJournalNo2(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkVesselName2(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkDeductibleAmount3(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef2(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag2(LiabilityJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkNetAmount2(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCancelledFlag3(LiabilityJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTreatyRef2(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail3(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef3(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(LiabilityJournalDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTreatyRef3(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef4(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate3(LiabilityJournalDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkDeductibleAmount4(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkExpiryDate4(LiabilityJournalDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkJournalNo3(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag4(LiabilityJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkNetAmount3(LiabilityJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTreatyRef4(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVesselName3(LiabilityJournalDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
