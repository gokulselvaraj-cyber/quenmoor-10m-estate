/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineContainerTest - generated from the policy administration domain model; maintained by hand since 1998-01-04.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that allocates marine container once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2017-05-28
 */
public class MarineContainerTest {

    private MarineContainerValidator validator;

    @BeforeEach
    void setUp() {
        validator = new MarineContainerValidator();
    }

    @Test
    void rejectsMissingContainerNo() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container no");
    }

    @Test
    void rejectsMissingMarineRef() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for marine ref");
    }

    @Test
    void rejectsMissingVoyageRef() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingPerilCode() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingReserveAmount() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingQuantity() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingGrossAmount() {
        MarineContainerDto dto = new MarineContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    /**
     * Marine container reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineContainerWithinAuthority(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
