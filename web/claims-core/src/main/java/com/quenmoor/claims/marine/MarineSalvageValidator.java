/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineSalvageValidator - generated from the policy administration domain model; maintained by hand since 2002-10-19.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates marine salvage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2024-10-17
 */
@Component
public class MarineSalvageValidator {

    public List<String> validate(MarineSalvageDto dto) {
        List<String> errors = new ArrayList<>();
        checkSalvageNo(dto, errors);
        checkMarineRef(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkLineCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkContactEmail(dto, errors);
        checkReserveAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkPriority(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkSalvageNo(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkStatusCode(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLineCount(MarineSalvageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVoyageRef(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveAmount(MarineSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLienFlag(MarineSalvageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority(MarineSalvageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCountryCode(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLineCount2(MarineSalvageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority2(MarineSalvageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkMarineRef2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkContactEmail3(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTreatyRef2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSalvageNo2(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkLineCount3(MarineSalvageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkMarineRef3(MarineSalvageDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

}
