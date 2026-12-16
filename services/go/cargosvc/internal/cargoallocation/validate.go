// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoallocation

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the cargo allocation.
func Validate(r *CargoAllocation) error {
	if err := validateAllocationNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	return nil
}

func validateAllocationNo(r *CargoAllocation) error {
	if strings.TrimSpace(r.AllocationNo) == "" {
		return fmt.Errorf("allocation no is required")
	}
	if len(r.AllocationNo) > 12 {
		return fmt.Errorf("allocation no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *CargoAllocation) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 10 {
		return fmt.Errorf("cargo ref exceeds 10 characters")
	}
	return nil
}

func validateVesselName(r *CargoAllocation) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateTaxAmount(r *CargoAllocation) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *CargoAllocation) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateApprovedFlag(r *CargoAllocation) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateNetAmount(r *CargoAllocation) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *CargoAllocation) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateRemarks(r *CargoAllocation) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateGrossAmount(r *CargoAllocation) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *CargoAllocation) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateContactEmail(r *CargoAllocation) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateRatePct(r *CargoAllocation) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 100000 {
		return ErrOverLimit
	}
	return nil
}

