/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAccumulationValidator - generated from the policy administration domain model; maintained by hand since 2018-10-27.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on liability accumulation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2013-10-09
 */
@Component
public class LiabilityAccumulationValidator {

    public List<String> validate(LiabilityAccumulationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAccumulationNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCancelledFlag(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCargoClass(dto, errors);
        checkGrossAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkBrokerRef(dto, errors);
        checkLineCount(dto, errors);
        checkNetAmount(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkAccumulationNo(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getAccumulationNo();
        if (value == null || value.isBlank()) {
            errors.add("Accumulation no is required");
        } else if (value.length() > 12) {
            errors.add("Accumulation no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkCreatedBy(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(LiabilityAccumulationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCancelledFlag(LiabilityAccumulationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVesselName(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCargoClass(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount(LiabilityAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfLoading(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkBrokerRef(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkNetAmount(LiabilityAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPriority(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkNetAmount2(LiabilityAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPriority2(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossAmount2(LiabilityAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLiabilityRef2(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef2(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkNetAmount3(LiabilityAccumulationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkLiabilityRef3(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkPriority3(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName2(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge2(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCargoClass2(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag2(LiabilityAccumulationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority4(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount2(LiabilityAccumulationDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName3(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLiabilityRef4(LiabilityAccumulationDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

}
