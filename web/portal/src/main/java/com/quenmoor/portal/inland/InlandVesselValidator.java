/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandVesselValidator - generated from the policy administration domain model; maintained by hand since 2000-07-14.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses inland vessel for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2000-09-25
 */
@Component
public class InlandVesselValidator {

    public List<String> validate(InlandVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkInlandRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkSumInsured(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkPriority(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkVesselNo(InlandVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPortOfLoading(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSumInsured(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPortOfDischarge(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag(InlandVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPriority(InlandVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCancelledFlag(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag2(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount2(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag3(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInlandRef2(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag4(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading2(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag5(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge3(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge4(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount2(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInlandRef3(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured2(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag6(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag7(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag2(InlandVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount3(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority2(InlandVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCancelledFlag8(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge5(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag3(InlandVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(InlandVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselNo2(InlandVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge6(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkReserveAmount4(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkInlandRef4(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag9(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount5(InlandVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCancelledFlag10(InlandVesselDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInlandRef5(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge7(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge8(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag5(InlandVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPortOfLoading4(InlandVesselDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkInlandRef6(InlandVesselDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

}
