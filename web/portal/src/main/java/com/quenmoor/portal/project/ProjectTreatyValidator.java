/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectTreatyValidator - generated from the policy administration domain model; maintained by hand since 2022-05-14.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags project treaty when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2013-02-07
 */
@Component
public class ProjectTreatyValidator {

    public List<String> validate(ProjectTreatyDto dto) {
        List<String> errors = new ArrayList<>();
        checkTreatyNo(dto, errors);
        checkProjectRef(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        checkVesselName(dto, errors);
        checkCountryCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkQuantity(dto, errors);
        checkTaxAmount(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkTreatyNo(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(ProjectTreatyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCountryCode(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossAmount(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkQuantity(ProjectTreatyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLienFlag(ProjectTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag2(ProjectTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode2(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCountryCode3(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkVesselName2(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag3(ProjectTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount2(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLienFlag4(ProjectTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount2(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag5(ProjectTreatyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity2(ProjectTreatyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount3(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossAmount3(ProjectTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkRemarks2(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkVesselName3(ProjectTreatyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
