// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokercommission

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the broker commission.
func Validate(r *BrokerCommission) error {
	if err := validateCommissionNo(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	return nil
}

func validateCommissionNo(r *BrokerCommission) error {
	if strings.TrimSpace(r.CommissionNo) == "" {
		return fmt.Errorf("commission no is required")
	}
	if len(r.CommissionNo) > 12 {
		return fmt.Errorf("commission no exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *BrokerCommission) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 16 {
		return fmt.Errorf("broker ref exceeds 16 characters")
	}
	return nil
}

func validateReserveAmount(r *BrokerCommission) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCountryCode(r *BrokerCommission) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validatePortOfDischarge(r *BrokerCommission) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validatePriority(r *BrokerCommission) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *BrokerCommission) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateRemarks(r *BrokerCommission) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateCreatedBy(r *BrokerCommission) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateUpdatedTs(r *BrokerCommission) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(1997, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateGrossAmount(r *BrokerCommission) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateEffectiveDate(r *BrokerCommission) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2001, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateDeductibleAmount(r *BrokerCommission) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

