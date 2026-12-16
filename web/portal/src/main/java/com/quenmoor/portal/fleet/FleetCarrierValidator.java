/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCarrierValidator - generated from the policy administration domain model; maintained by hand since 2016-12-17.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts fleet carrier so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2010-04-15
 */
@Component
public class FleetCarrierValidator {

    public List<String> validate(FleetCarrierDto dto) {
        List<String> errors = new ArrayList<>();
        checkCarrierNo(dto, errors);
        checkFleetRef(dto, errors);
        checkSumInsured(dto, errors);
        checkContactEmail(dto, errors);
        checkCancelledFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkQuantity(dto, errors);
        checkRatePct(dto, errors);
        checkPerilCode(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkCarrierNo(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkSumInsured(FleetCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkContactEmail(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag(FleetCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag(FleetCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity(FleetCarrierDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkRatePct(FleetCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkPerilCode(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkBrokerRef(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSumInsured2(FleetCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkQuantity2(FleetCarrierDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag2(FleetCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRatePct2(FleetCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag2(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag2(FleetCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag3(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag5(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag3(FleetCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkBrokerRef3(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCarrierNo2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef4(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkFleetRef2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef5(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkFleetRef3(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag3(FleetCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag6(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRatePct3(FleetCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkLienFlag4(FleetCarrierDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag7(FleetCarrierDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCancelledFlag4(FleetCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkFleetRef4(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkInsuredName4(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkBrokerRef6(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContactEmail2(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkFleetRef5(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

    private void checkFleetRef6(FleetCarrierDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 10) {
            errors.add("Fleet ref must not exceed 10 characters");
        }
    }

}
