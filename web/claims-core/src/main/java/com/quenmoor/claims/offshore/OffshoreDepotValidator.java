/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreDepotValidator - generated from the policy administration domain model; maintained by hand since 2009-02-09.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates offshore depot after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-04-21
 */
@Component
public class OffshoreDepotValidator {

    public List<String> validate(OffshoreDepotDto dto) {
        List<String> errors = new ArrayList<>();
        checkDepotNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkRatePct(dto, errors);
        checkQuantity(dto, errors);
        checkPortOfLoading(dto, errors);
        checkPerilCode(dto, errors);
        checkStatusCode(dto, errors);
        checkCargoClass(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkDepotNo(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(OffshoreDepotDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRatePct(OffshoreDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPortOfLoading(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPerilCode(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStatusCode(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCargoClass(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLineCount(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount2(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkQuantity2(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCargoClass2(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkQuantity3(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLineCount4(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate2(OffshoreDepotDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass3(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkDepotNo2(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkQuantity4(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity5(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPortOfLoading2(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRatePct2(OffshoreDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLineCount5(OffshoreDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRatePct3(OffshoreDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSettlementDate3(OffshoreDepotDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate4(OffshoreDepotDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkDepotNo3(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading3(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCargoClass4(OffshoreDepotDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
