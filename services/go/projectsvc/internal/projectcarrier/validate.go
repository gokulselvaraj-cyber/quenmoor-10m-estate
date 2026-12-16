// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcarrier

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the project carrier.
func Validate(r *ProjectCarrier) error {
	if err := validateCarrierNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	return nil
}

func validateCarrierNo(r *ProjectCarrier) error {
	if strings.TrimSpace(r.CarrierNo) == "" {
		return fmt.Errorf("carrier no is required")
	}
	if len(r.CarrierNo) > 12 {
		return fmt.Errorf("carrier no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *ProjectCarrier) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 16 {
		return fmt.Errorf("project ref exceeds 16 characters")
	}
	return nil
}

func validateDeductibleAmount(r *ProjectCarrier) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *ProjectCarrier) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateVoyageRef(r *ProjectCarrier) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateCurrencyCode(r *ProjectCarrier) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validatePriority(r *ProjectCarrier) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateInsuredName(r *ProjectCarrier) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateReserveAmount(r *ProjectCarrier) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossWeightKg(r *ProjectCarrier) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 250000000 {
		return ErrOverLimit
	}
	return nil
}

