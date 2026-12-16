/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetWarrantyTest - generated from the policy administration domain model; maintained by hand since 2003-10-01.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that flags fleet warranty for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2002-01-05
 */
public class FleetWarrantyTest {

    private FleetWarrantyValidator validator;

    @BeforeEach
    void setUp() {
        validator = new FleetWarrantyValidator();
    }

    @Test
    void rejectsMissingWarrantyNo() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for warranty no");
    }

    @Test
    void rejectsMissingFleetRef() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for fleet ref");
    }

    @Test
    void rejectsMissingVoyageRef() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingPerilCode() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        FleetWarrantyDto dto = new FleetWarrantyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    /**
     * Fleet warranty extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetWarrantyWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Fleet warranty flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetWarrantyWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
