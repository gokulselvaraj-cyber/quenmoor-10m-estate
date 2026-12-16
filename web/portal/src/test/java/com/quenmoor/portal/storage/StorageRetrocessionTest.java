/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRetrocessionTest - generated from the policy administration domain model; maintained by hand since 2014-10-16.
 */
package com.quenmoor.portal.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reconciles storage retrocession for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-09-26
 */
public class StorageRetrocessionTest {

    private StorageRetrocessionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageRetrocessionValidator();
    }

    @Test
    void rejectsMissingRetrocessionNo() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for retrocession no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingVesselName() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingBrokerRef() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingQuantity() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingCreatedBy() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingLienFlag() {
        StorageRetrocessionDto dto = new StorageRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    /**
     * Storage retrocession reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRetrocessionWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage retrocession validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRetrocessionWithinAppetite2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage retrocession enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRetrocessionWithinAppetite3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage retrocession posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRetrocessionWithinAppetite4(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage retrocession reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRetrocessionWithinAppetite5(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
