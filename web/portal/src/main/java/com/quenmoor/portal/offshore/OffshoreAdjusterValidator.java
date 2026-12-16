/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2022-06-03.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates offshore adjuster ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2000-11-12
 */
@Component
public class OffshoreAdjusterValidator {

    public List<String> validate(OffshoreAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkCargoClass(dto, errors);
        checkCreatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkQuantity(dto, errors);
        checkPriority(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag(OffshoreAdjusterDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount(OffshoreAdjusterDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCargoClass(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCreatedTs(OffshoreAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount(OffshoreAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity(OffshoreAdjusterDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority(OffshoreAdjusterDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail2(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkAdjusterNo2(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(OffshoreAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkApprovedFlag2(OffshoreAdjusterDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCargoClass2(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs3(OffshoreAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority2(OffshoreAdjusterDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedTs4(OffshoreAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPriority3(OffshoreAdjusterDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedTs5(OffshoreAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkAdjusterNo3(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContactEmail3(OffshoreAdjusterDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
