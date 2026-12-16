/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAccumulationValidator - generated from the policy administration domain model; maintained by hand since 2024-11-07.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates reinsurance accumulation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2002-10-01
 */
@Component
public class ReinsuranceAccumulationValidator {

    public List<String> validate(ReinsuranceAccumulationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAccumulationNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCountryCode(dto, errors);
        checkTreatyRef(dto, errors);
        checkRatePct(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfLoading(dto, errors);
        checkStatusCode(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkAccumulationNo(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTreatyRef(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRatePct(ReinsuranceAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRemarks(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs(ReinsuranceAccumulationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfLoading(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContainerCount(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCountryCode2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs2(ReinsuranceAccumulationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfLoading2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount2(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCountryCode3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContainerCount3(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCountryCode4(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkAccumulationNo2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkRemarks2(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount4(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedTs3(ReinsuranceAccumulationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContainerCount5(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkAccumulationNo3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkAccumulationNo4(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkAccumulationNo5(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkContainerCount6(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode5(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkAccumulationNo6(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkContainerCount7(ReinsuranceAccumulationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkRatePct2(ReinsuranceAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs4(ReinsuranceAccumulationDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCountryCode6(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCountryCode7(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkReinsuranceRef4(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRemarks3(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkAccumulationNo7(ReinsuranceAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

}
