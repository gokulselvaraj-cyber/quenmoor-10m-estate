// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetpolicy

import (
	"errors"
	"fmt"
	"math"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea fleet policy.
func Validate(r *EmeaFleetPolicy) error {
	if err := validatePolicyNo(r); err != nil {
		return err
	}
	if err := validateFleetRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	return nil
}

func validatePolicyNo(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.PolicyNo) == "" {
		return fmt.Errorf("policy no is required")
	}
	if len(r.PolicyNo) > 12 {
		return fmt.Errorf("policy no exceeds 12 characters")
	}
	return nil
}

func validateFleetRef(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.FleetRef) == "" {
		return fmt.Errorf("fleet ref is required")
	}
	if len(r.FleetRef) > 10 {
		return fmt.Errorf("fleet ref exceeds 10 characters")
	}
	return nil
}

func validateLineCount(r *EmeaFleetPolicy) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaFleetPolicy) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePerilCode(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateSurveyorRef(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateTaxAmount(r *EmeaFleetPolicy) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *EmeaFleetPolicy) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSurveyorRef2(r *EmeaFleetPolicy) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

// IsEmeaFleetPolicyWithinAppetite8 posts emea fleet policy after the broker amends the slip.
func IsEmeaFleetPolicyWithinAppetite8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaFleetPolicyWithinAuthority6 reconciles emea fleet policy for the nightly close.
func IsEmeaFleetPolicyWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

