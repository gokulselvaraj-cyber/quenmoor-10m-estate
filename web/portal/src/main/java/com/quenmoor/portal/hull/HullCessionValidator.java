/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCessionValidator - generated from the policy administration domain model; maintained by hand since 1996-05-13.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates hull cession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2015-06-18
 */
@Component
public class HullCessionValidator {

    public List<String> validate(HullCessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCessionNo(dto, errors);
        checkHullRef(dto, errors);
        checkRemarks(dto, errors);
        checkPerilCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkPriority(dto, errors);
        checkGrossAmount(dto, errors);
        return errors;
    }

    private void checkCessionNo(HullCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullCessionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkRemarks(HullCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPerilCode(HullCessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag(HullCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount(HullCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCancelledFlag(HullCessionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPriority(HullCessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossAmount(HullCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPriority2(HullCessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkRemarks2(HullCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPerilCode2(HullCessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPerilCode3(HullCessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkHullRef2(HullCessionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkCessionNo2(HullCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkRemarks3(HullCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount2(HullCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode4(HullCessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount2(HullCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkHullRef3(HullCessionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag2(HullCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkHullRef4(HullCessionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkPriority3(HullCessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCessionNo3(HullCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(HullCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

}
