/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCessionValidator - generated from the policy administration domain model; maintained by hand since 2015-05-22.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on transit cession when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2013-09-25
 */
@Component
public class TransitCessionValidator {

    public List<String> validate(TransitCessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCessionNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkNetAmount(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkCessionNo(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitCessionDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(TransitCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedTs(TransitCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkNetAmount(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkQuantity(TransitCessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(TransitCessionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPriority(TransitCessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass2(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkNetAmount2(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkDeductibleAmount2(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPriority2(TransitCessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkNetAmount3(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCargoClass3(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCessionNo2(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(TransitCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag2(TransitCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTransitRef2(TransitCessionDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkNetAmount4(TransitCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCessionNo3(TransitCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkTransitRef3(TransitCessionDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

}
