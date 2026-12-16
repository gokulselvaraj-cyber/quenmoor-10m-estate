// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetslip

import (
	"errors"
	"fmt"
	"math"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea fleet slip.
func Validate(r *EmeaFleetSlip) error {
	if err := validateSlipNo(r); err != nil {
		return err
	}
	if err := validateFleetRef(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	return nil
}

func validateSlipNo(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.SlipNo) == "" {
		return fmt.Errorf("slip no is required")
	}
	if len(r.SlipNo) > 12 {
		return fmt.Errorf("slip no exceeds 12 characters")
	}
	return nil
}

func validateFleetRef(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.FleetRef) == "" {
		return fmt.Errorf("fleet ref is required")
	}
	if len(r.FleetRef) > 16 {
		return fmt.Errorf("fleet ref exceeds 16 characters")
	}
	return nil
}

func validateCreatedBy(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateCountryCode(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateStatusCode(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateTaxAmount(r *EmeaFleetSlip) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateGrossWeightKg(r *EmeaFleetSlip) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateCountryCode2(r *EmeaFleetSlip) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

// IsEmeaFleetSlipWithinAuthority8 screens emea fleet slip for the monthly bordereau.
func IsEmeaFleetSlipWithinAuthority8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

