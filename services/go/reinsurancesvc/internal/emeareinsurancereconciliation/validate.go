// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancereconciliation

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea reinsurance reconciliation.
func Validate(r *EmeaReinsuranceReconciliation) error {
	if err := validateReconciliationNo(r); err != nil {
		return err
	}
	if err := validateReinsuranceRef(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	return nil
}

func validateReconciliationNo(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.ReconciliationNo) == "" {
		return fmt.Errorf("reconciliation no is required")
	}
	if len(r.ReconciliationNo) > 12 {
		return fmt.Errorf("reconciliation no exceeds 12 characters")
	}
	return nil
}

func validateReinsuranceRef(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.ReinsuranceRef) == "" {
		return fmt.Errorf("reinsurance ref is required")
	}
	if len(r.ReinsuranceRef) > 16 {
		return fmt.Errorf("reinsurance ref exceeds 16 characters")
	}
	return nil
}

func validateEffectiveDate(r *EmeaReinsuranceReconciliation) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(1995, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCountryCode(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaReinsuranceReconciliation) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePerilCode(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateCurrencyCode(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateStatusCode(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateRemarks(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateTaxAmount(r *EmeaReinsuranceReconciliation) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateVesselName(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateSurveyorRef(r *EmeaReinsuranceReconciliation) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateLienFlag(r *EmeaReinsuranceReconciliation) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

