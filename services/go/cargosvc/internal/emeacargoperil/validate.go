// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoperil

import (
	"errors"
	"fmt"
	"math"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea cargo peril.
func Validate(r *EmeaCargoPeril) error {
	if err := validatePerilNo(r); err != nil {
		return err
	}
	if err := validateCargoRef(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	return nil
}

func validatePerilNo(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.PerilNo) == "" {
		return fmt.Errorf("peril no is required")
	}
	if len(r.PerilNo) > 12 {
		return fmt.Errorf("peril no exceeds 12 characters")
	}
	return nil
}

func validateCargoRef(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 12 {
		return fmt.Errorf("cargo ref exceeds 12 characters")
	}
	return nil
}

func validateStatusCode(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateInsuredName(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateSettlementDate(r *EmeaCargoPeril) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2012, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateSumInsured(r *EmeaCargoPeril) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedTs(r *EmeaCargoPeril) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(2007, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateLienFlag(r *EmeaCargoPeril) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateVoyageRef(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateCargoRef2(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 12 {
		return fmt.Errorf("cargo ref exceeds 12 characters")
	}
	return nil
}

func validateCargoRef3(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.CargoRef) == "" {
		return fmt.Errorf("cargo ref is required")
	}
	if len(r.CargoRef) > 12 {
		return fmt.Errorf("cargo ref exceeds 12 characters")
	}
	return nil
}

func validateInsuredName2(r *EmeaCargoPeril) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

// IsEmeaCargoPerilWithinAuthority6 validates emea cargo peril for the nightly close.
func IsEmeaCargoPerilWithinAuthority6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

