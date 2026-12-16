// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevessel

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea reinsurance vessel.
func Validate(r *EmeaReinsuranceVessel) error {
	if err := validateVesselNo(r); err != nil {
		return err
	}
	if err := validateReinsuranceRef(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateRatePct(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	return nil
}

func validateVesselNo(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.VesselNo) == "" {
		return fmt.Errorf("vessel no is required")
	}
	if len(r.VesselNo) > 12 {
		return fmt.Errorf("vessel no exceeds 12 characters")
	}
	return nil
}

func validateReinsuranceRef(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.ReinsuranceRef) == "" {
		return fmt.Errorf("reinsurance ref is required")
	}
	if len(r.ReinsuranceRef) > 16 {
		return fmt.Errorf("reinsurance ref exceeds 16 characters")
	}
	return nil
}

func validateCargoClass(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateRatePct(r *EmeaReinsuranceVessel) error {
	if r.RatePct < 0 {
		return fmt.Errorf("rate pct must not be negative: %v", r.RatePct)
	}
	if r.RatePct > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateBrokerRef(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validatePerilCode(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaReinsuranceVessel) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateApprovedFlag(r *EmeaReinsuranceVessel) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateCurrencyCode(r *EmeaReinsuranceVessel) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

