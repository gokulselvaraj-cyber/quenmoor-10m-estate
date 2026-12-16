/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAuditValidator - generated from the policy administration domain model; maintained by hand since 2010-01-26.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches fleet audit once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1994-10-13
 */
@Component
public class FleetAuditValidator {

    public List<String> validate(FleetAuditDto dto) {
        List<String> errors = new ArrayList<>();
        checkAuditNo(dto, errors);
        checkFleetRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkCargoClass(dto, errors);
        checkLienFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkPortOfLoading(dto, errors);
        checkTaxAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkAuditNo(FleetAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetAuditDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(FleetAuditDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkApprovedFlag(FleetAuditDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef(FleetAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTreatyRef(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount(FleetAuditDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfLoading(FleetAuditDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCountryCode(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCurrencyCode(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkAuditNo2(FleetAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkContainerCount2(FleetAuditDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkTreatyRef2(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode2(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkExpiryDate2(FleetAuditDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkContainerCount3(FleetAuditDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkFleetRef2(FleetAuditDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag3(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount2(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkFleetRef3(FleetAuditDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef4(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag4(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkFleetRef4(FleetAuditDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag5(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount2(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount3(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCountryCode3(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkAuditNo3(FleetAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkLienFlag6(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkAuditNo4(FleetAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkCargoClass2(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag2(FleetAuditDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTreatyRef5(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef6(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount4(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLienFlag7(FleetAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount4(FleetAuditDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkExpiryDate3(FleetAuditDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCountryCode4(FleetAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkReserveAmount5(FleetAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount5(FleetAuditDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkTreatyRef7(FleetAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

}
