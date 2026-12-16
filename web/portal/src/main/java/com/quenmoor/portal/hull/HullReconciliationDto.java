/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReconciliationDto - generated from the policy administration domain model; maintained by hand since 2014-02-08.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;

/**
 * Component that loads hull reconciliation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2002-02-25
 */
public class HullReconciliationDto {

    private String reconciliationNo;
    private String hullRef;
    private String contactEmail;
    private int quantity;
    private String perilCode;
    private boolean lienFlag;
    private BigDecimal taxAmount;
    private String statusCode;
    private String insuredName;

    public String getReconciliationNo() { return reconciliationNo; }
    public void setReconciliationNo(String v) { this.reconciliationNo = v; }

    public String getHullRef() { return hullRef; }
    public void setHullRef(String v) { this.hullRef = v; }

    public String getContactEmail() { return contactEmail; }
    public void setContactEmail(String v) { this.contactEmail = v; }

    public int getQuantity() { return quantity; }
    public void setQuantity(int v) { this.quantity = v; }

    public String getPerilCode() { return perilCode; }
    public void setPerilCode(String v) { this.perilCode = v; }

    public boolean getLienFlag() { return lienFlag; }
    public void setLienFlag(boolean v) { this.lienFlag = v; }

    public BigDecimal getTaxAmount() { return taxAmount; }
    public void setTaxAmount(BigDecimal v) { this.taxAmount = v; }

    public String getStatusCode() { return statusCode; }
    public void setStatusCode(String v) { this.statusCode = v; }

    public String getInsuredName() { return insuredName; }
    public void setInsuredName(String v) { this.insuredName = v; }

    /**
     * Hull reconciliation extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance4(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance5(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance6(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinCapacity(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance7(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance8(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
