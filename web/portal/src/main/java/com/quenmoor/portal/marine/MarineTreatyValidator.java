/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineTreatyValidator - generated from the policy administration domain model; maintained by hand since 2017-08-03.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on marine treaty before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2024-08-02
 */
@Component
public class MarineTreatyValidator {

    public List<String> validate(MarineTreatyDto dto) {
        List<String> errors = new ArrayList<>();
        checkTreatyNo(dto, errors);
        checkMarineRef(dto, errors);
        checkRemarks(dto, errors);
        checkPriority(dto, errors);
        checkNetAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedTs(dto, errors);
        checkVoyageRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkContactEmail(dto, errors);
        checkApprovedFlag(dto, errors);
        return errors;
    }

    private void checkTreatyNo(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkRemarks(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPriority(MarineTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkNetAmount(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSumInsured(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedTs(MarineTreatyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(MarineTreatyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs(MarineTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContactEmail(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag(MarineTreatyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSumInsured2(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkApprovedFlag2(MarineTreatyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority2(MarineTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs2(MarineTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag3(MarineTreatyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkNetAmount2(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkUpdatedTs3(MarineTreatyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured3(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTreatyNo2(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkPriority3(MarineTreatyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag4(MarineTreatyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkNetAmount3(MarineTreatyDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRemarks2(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTreatyNo3(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getTreatyNo();
        if (value == null || value.isBlank()) {
            errors.add("Treaty no is required");
        } else if (value.length() > 12) {
            errors.add("Treaty no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag5(MarineTreatyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks3(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkMarineRef2(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkContactEmail2(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef2(MarineTreatyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
