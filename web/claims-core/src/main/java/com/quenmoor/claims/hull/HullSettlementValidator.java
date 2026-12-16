/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSettlementValidator - generated from the policy administration domain model; maintained by hand since 2005-12-28.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts hull settlement ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2012-09-12
 */
@Component
public class HullSettlementValidator {

    public List<String> validate(HullSettlementDto dto) {
        List<String> errors = new ArrayList<>();
        checkSettlementNo(dto, errors);
        checkHullRef(dto, errors);
        checkVesselName(dto, errors);
        checkRatePct(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCreatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        checkTreatyRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkQuantity(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkSettlementNo(HullSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullSettlementDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkVesselName(HullSettlementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkRatePct(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkEffectiveDate(HullSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedTs(HullSettlementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy(HullSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkTreatyRef(HullSettlementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity(HullSettlementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkUpdatedTs(HullSettlementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCargoClass(HullSettlementDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(HullSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementNo2(HullSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkQuantity2(HullSettlementDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName2(HullSettlementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTreatyRef2(HullSettlementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRatePct2(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkDeductibleAmount2(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedBy2(HullSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkHullRef2(HullSettlementDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(HullSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(HullSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct3(HullSettlementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
