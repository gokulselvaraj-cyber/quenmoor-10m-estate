/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreVesselValidator - generated from the policy administration domain model; maintained by hand since 2020-06-20.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates offshore vessel for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2013-07-09
 */
@Component
public class OffshoreVesselValidator {

    public List<String> validate(OffshoreVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkPerilCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkVesselNo(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(OffshoreVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate(OffshoreVesselDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPerilCode(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs(OffshoreVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkDeductibleAmount(OffshoreVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs(OffshoreVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(OffshoreVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(OffshoreVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef2(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVesselNo2(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkCreatedBy2(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(OffshoreVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkOffshoreRef4(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs3(OffshoreVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs2(OffshoreVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPerilCode2(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedTs3(OffshoreVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVesselNo3(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs4(OffshoreVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs5(OffshoreVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy3(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVesselNo4(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(OffshoreVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselNo5(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(OffshoreVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs4(OffshoreVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode3(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVoyageRef4(OffshoreVesselDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
