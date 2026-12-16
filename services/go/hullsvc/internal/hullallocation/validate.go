// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullallocation

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the hull allocation.
func Validate(r *HullAllocation) error {
	if err := validateAllocationNo(r); err != nil {
		return err
	}
	if err := validateHullRef(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	return nil
}

func validateAllocationNo(r *HullAllocation) error {
	if strings.TrimSpace(r.AllocationNo) == "" {
		return fmt.Errorf("allocation no is required")
	}
	if len(r.AllocationNo) > 12 {
		return fmt.Errorf("allocation no exceeds 12 characters")
	}
	return nil
}

func validateHullRef(r *HullAllocation) error {
	if strings.TrimSpace(r.HullRef) == "" {
		return fmt.Errorf("hull ref is required")
	}
	if len(r.HullRef) > 12 {
		return fmt.Errorf("hull ref exceeds 12 characters")
	}
	return nil
}

func validateNetAmount(r *HullAllocation) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *HullAllocation) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *HullAllocation) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateEffectiveDate(r *HullAllocation) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2010, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCountryCode(r *HullAllocation) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateApprovedFlag(r *HullAllocation) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateCancelledFlag(r *HullAllocation) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateQuantity(r *HullAllocation) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePriority(r *HullAllocation) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateInsuredName(r *HullAllocation) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

