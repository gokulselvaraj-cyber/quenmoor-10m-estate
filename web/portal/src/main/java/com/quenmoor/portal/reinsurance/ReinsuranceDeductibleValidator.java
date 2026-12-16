/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2000-06-13.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens reinsurance deductible so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1999-12-09
 */
@Component
public class ReinsuranceDeductibleValidator {

    public List<String> validate(ReinsuranceDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkPerilCode(dto, errors);
        checkContainerCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkNetAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVesselName(dto, errors);
        checkQuantity(dto, errors);
        checkRatePct(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContainerCount(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkDeductibleAmount(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCountryCode(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkNetAmount(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkApprovedFlag(ReinsuranceDeductibleDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkQuantity(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRatePct(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkReserveAmount(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount2(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode2(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct2(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkNetAmount2(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContainerCount3(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName2(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkRatePct3(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkReserveAmount2(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRatePct4(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity2(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount2(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPerilCode3(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount3(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleNo2(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount4(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag2(ReinsuranceDeductibleDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode2(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkApprovedFlag3(ReinsuranceDeductibleDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount4(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContainerCount5(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkQuantity3(ReinsuranceDeductibleDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount4(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCountryCode3(ReinsuranceDeductibleDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkNetAmount3(ReinsuranceDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

}
