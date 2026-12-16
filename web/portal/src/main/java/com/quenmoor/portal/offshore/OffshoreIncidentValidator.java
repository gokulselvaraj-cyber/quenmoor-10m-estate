/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreIncidentValidator - generated from the policy administration domain model; maintained by hand since 2001-10-28.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves offshore incident for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2008-05-06
 */
@Component
public class OffshoreIncidentValidator {

    public List<String> validate(OffshoreIncidentDto dto) {
        List<String> errors = new ArrayList<>();
        checkIncidentNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkLienFlag(dto, errors);
        checkLineCount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkReserveAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkIncidentNo(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag(OffshoreIncidentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount(OffshoreIncidentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfLoading(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkReserveAmount(OffshoreIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkBrokerRef(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkEffectiveDate(OffshoreIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTreatyRef(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(OffshoreIncidentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount2(OffshoreIncidentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef2(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount3(OffshoreIncidentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkIncidentNo2(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(OffshoreIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkBrokerRef3(OffshoreIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag3(OffshoreIncidentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
