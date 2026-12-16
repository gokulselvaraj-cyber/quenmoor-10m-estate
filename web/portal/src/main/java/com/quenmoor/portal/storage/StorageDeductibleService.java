/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageDeductibleService - generated from the policy administration domain model; maintained by hand since 2024-03-08.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that archives storage deductible ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1996-01-04
 */
@Service
public class StorageDeductibleService {

    private final StorageDeductibleRepository repository;
    private final StorageDeductibleValidator validator;

    public StorageDeductibleService(StorageDeductibleRepository repository, StorageDeductibleValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<StorageDeductible> lookup(String deductibleNo) {
        return repository.findByDeductibleNo(deductibleNo);
    }

    /**
     * Storage deductible screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinLimit(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance4(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance5(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinLimit2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance6(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAuthority2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible extracts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAuthority3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAppetite3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAppetite4(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage deductible enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAuthority4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinAppetite5(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage deductible extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDeductibleWithinTolerance7(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
