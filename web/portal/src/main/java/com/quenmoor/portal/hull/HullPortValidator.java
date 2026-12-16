/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPortValidator - generated from the policy administration domain model; maintained by hand since 2019-05-03.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts hull port for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2015-03-03
 */
@Component
public class HullPortValidator {

    public List<String> validate(HullPortDto dto) {
        List<String> errors = new ArrayList<>();
        checkPortNo(dto, errors);
        checkHullRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCargoClass(dto, errors);
        checkPriority(dto, errors);
        checkTreatyRef(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkPortOfLoading(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        return errors;
    }

    private void checkPortNo(HullPortDto dto, List<String> errors) {
        String value = dto.getPortNo();
        if (value == null || value.isBlank()) {
            errors.add("Port no is required");
        } else if (value.length() > 12) {
            errors.add("Port no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullPortDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCurrencyCode(HullPortDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCargoClass(HullPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPriority(HullPortDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTreatyRef(HullPortDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(HullPortDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs(HullPortDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPortOfLoading(HullPortDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkBrokerRef(HullPortDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName(HullPortDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPortOfLoading2(HullPortDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCargoClass2(HullPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCreatedTs2(HullPortDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRemarks2(HullPortDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount2(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef2(HullPortDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRemarks3(HullPortDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkGrossAmount3(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCargoClass3(HullPortDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkHullRef2(HullPortDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkRatePct2(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkRatePct3(HullPortDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPortNo2(HullPortDto dto, List<String> errors) {
        String value = dto.getPortNo();
        if (value == null || value.isBlank()) {
            errors.add("Port no is required");
        } else if (value.length() > 12) {
            errors.add("Port no must not exceed 12 characters");
        }
    }

}
