// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexposure

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea offshore exposure.
func Validate(r *EmeaOffshoreExposure) error {
	if err := validateExposureNo(r); err != nil {
		return err
	}
	if err := validateOffshoreRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	return nil
}

func validateExposureNo(r *EmeaOffshoreExposure) error {
	if strings.TrimSpace(r.ExposureNo) == "" {
		return fmt.Errorf("exposure no is required")
	}
	if len(r.ExposureNo) > 12 {
		return fmt.Errorf("exposure no exceeds 12 characters")
	}
	return nil
}

func validateOffshoreRef(r *EmeaOffshoreExposure) error {
	if strings.TrimSpace(r.OffshoreRef) == "" {
		return fmt.Errorf("offshore ref is required")
	}
	if len(r.OffshoreRef) > 16 {
		return fmt.Errorf("offshore ref exceeds 16 characters")
	}
	return nil
}

func validateGrossAmount(r *EmeaOffshoreExposure) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *EmeaOffshoreExposure) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(1990, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateReserveAmount(r *EmeaOffshoreExposure) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *EmeaOffshoreExposure) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaOffshoreExposure) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSumInsured(r *EmeaOffshoreExposure) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *EmeaOffshoreExposure) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

