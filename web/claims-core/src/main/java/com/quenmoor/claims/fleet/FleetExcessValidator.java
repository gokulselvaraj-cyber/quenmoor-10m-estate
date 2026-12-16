/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExcessValidator - generated from the policy administration domain model; maintained by hand since 2006-09-23.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet excess for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2008-06-02
 */
@Component
public class FleetExcessValidator {

    public List<String> validate(FleetExcessDto dto) {
        List<String> errors = new ArrayList<>();
        checkExcessNo(dto, errors);
        checkFleetRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkRatePct(dto, errors);
        checkSumInsured(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkExcessNo(FleetExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetExcessDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(FleetExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag(FleetExcessDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct(FleetExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured(FleetExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag(FleetExcessDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag(FleetExcessDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(FleetExcessDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPriority(FleetExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef2(FleetExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContactEmail2(FleetExcessDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkExcessNo2(FleetExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkExcessNo3(FleetExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(FleetExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail3(FleetExcessDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkExcessNo4(FleetExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag2(FleetExcessDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef3(FleetExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority2(FleetExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPriority3(FleetExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef4(FleetExcessDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag2(FleetExcessDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSumInsured3(FleetExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkExcessNo5(FleetExcessDto dto, List<String> errors) {
        String value = dto.getExcessNo();
        if (value == null || value.isBlank()) {
            errors.add("Excess no is required");
        } else if (value.length() > 12) {
            errors.add("Excess no must not exceed 12 characters");
        }
    }

    private void checkRatePct2(FleetExcessDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPriority4(FleetExcessDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag3(FleetExcessDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkFleetRef2(FleetExcessDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

}
