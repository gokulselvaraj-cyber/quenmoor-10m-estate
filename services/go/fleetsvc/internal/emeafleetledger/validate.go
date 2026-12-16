// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetledger

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea fleet ledger.
func Validate(r *EmeaFleetLedger) error {
	if err := validateLedgerNo(r); err != nil {
		return err
	}
	if err := validateFleetRef(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	return nil
}

func validateLedgerNo(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.LedgerNo) == "" {
		return fmt.Errorf("ledger no is required")
	}
	if len(r.LedgerNo) > 12 {
		return fmt.Errorf("ledger no exceeds 12 characters")
	}
	return nil
}

func validateFleetRef(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.FleetRef) == "" {
		return fmt.Errorf("fleet ref is required")
	}
	if len(r.FleetRef) > 10 {
		return fmt.Errorf("fleet ref exceeds 10 characters")
	}
	return nil
}

func validateSumInsured(r *EmeaFleetLedger) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateVesselName(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateGrossAmount(r *EmeaFleetLedger) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateUpdatedTs(r *EmeaFleetLedger) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(2004, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateTaxAmount(r *EmeaFleetLedger) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCancelledFlag(r *EmeaFleetLedger) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateCargoClass(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateContactEmail(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateCurrencyCode(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateContainerCount(r *EmeaFleetLedger) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePerilCode(r *EmeaFleetLedger) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

