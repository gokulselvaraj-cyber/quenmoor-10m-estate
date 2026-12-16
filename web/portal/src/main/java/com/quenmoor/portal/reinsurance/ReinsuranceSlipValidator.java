/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSlipValidator - generated from the policy administration domain model; maintained by hand since 1995-09-21.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts reinsurance slip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1995-02-18
 */
@Component
public class ReinsuranceSlipValidator {

    public List<String> validate(ReinsuranceSlipDto dto) {
        List<String> errors = new ArrayList<>();
        checkSlipNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkCargoClass(dto, errors);
        checkContactEmail(dto, errors);
        checkReserveAmount(dto, errors);
        checkVesselName(dto, errors);
        checkSettlementDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkSlipNo(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getSlipNo();
        if (value == null || value.isBlank()) {
            errors.add("Slip no is required");
        } else if (value.length() > 12) {
            errors.add("Slip no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(ReinsuranceSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCargoClass(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContactEmail(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveAmount(ReinsuranceSlipDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkVesselName(ReinsuranceSlipDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSettlementDate(ReinsuranceSlipDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkApprovedFlag(ReinsuranceSlipDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount(ReinsuranceSlipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
