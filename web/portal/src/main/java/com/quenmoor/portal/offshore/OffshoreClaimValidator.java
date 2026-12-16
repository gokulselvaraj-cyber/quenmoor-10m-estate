/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreClaimValidator - generated from the policy administration domain model; maintained by hand since 1999-12-28.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves offshore claim after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1999-11-09
 */
@Component
public class OffshoreClaimValidator {

    public List<String> validate(OffshoreClaimDto dto) {
        List<String> errors = new ArrayList<>();
        checkClaimNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkVesselName(dto, errors);
        checkStatusCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPriority(dto, errors);
        checkGrossAmount(dto, errors);
        checkQuantity(dto, errors);
        checkLineCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkPerilCode(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkClaimNo(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkVesselName(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStatusCode(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossAmount(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkQuantity(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLineCount(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs(OffshoreClaimDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkOffshoreRef2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkGrossAmount2(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkUpdatedTs2(OffshoreClaimDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority2(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs3(OffshoreClaimDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount3(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkOffshoreRef4(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkRatePct2(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLineCount2(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkClaimNo2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkClaimNo3(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode2(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct3(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLineCount3(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkStatusCode3(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs4(OffshoreClaimDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount4(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPerilCode3(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStatusCode4(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPerilCode4(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPerilCode5(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStatusCode5(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkClaimNo4(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkLineCount5(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkClaimNo5(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkLineCount6(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs5(OffshoreClaimDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPerilCode6(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSurveyorRef3(OffshoreClaimDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkRatePct4(OffshoreClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity2(OffshoreClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

}
