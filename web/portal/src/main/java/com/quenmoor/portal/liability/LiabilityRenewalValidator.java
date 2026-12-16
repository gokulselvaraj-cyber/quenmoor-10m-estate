/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRenewalValidator - generated from the policy administration domain model; maintained by hand since 2021-05-01.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates liability renewal before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2025-12-15
 */
@Component
public class LiabilityRenewalValidator {

    public List<String> validate(LiabilityRenewalDto dto) {
        List<String> errors = new ArrayList<>();
        checkRenewalNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkCountryCode(dto, errors);
        checkContainerCount(dto, errors);
        checkPriority(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkRatePct(dto, errors);
        checkStatusCode(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkRenewalNo(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCountryCode(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkContainerCount(LiabilityRenewalDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPriority(LiabilityRenewalDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkDeductibleAmount(LiabilityRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfLoading(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct(LiabilityRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatusCode(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRenewalNo2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkPriority2(LiabilityRenewalDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCountryCode2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkStatusCode2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRatePct2(LiabilityRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPortOfLoading2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading3(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLiabilityRef2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef3(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef4(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRatePct3(LiabilityRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatusCode3(LiabilityRenewalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
