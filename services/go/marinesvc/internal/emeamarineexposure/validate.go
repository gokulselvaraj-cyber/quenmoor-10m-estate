// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexposure

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea marine exposure.
func Validate(r *EmeaMarineExposure) error {
	if err := validateExposureNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateTaxAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	return nil
}

func validateExposureNo(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.ExposureNo) == "" {
		return fmt.Errorf("exposure no is required")
	}
	if len(r.ExposureNo) > 12 {
		return fmt.Errorf("exposure no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 10 {
		return fmt.Errorf("marine ref exceeds 10 characters")
	}
	return nil
}

func validateTaxAmount(r *EmeaMarineExposure) error {
	if r.TaxAmount < 0 {
		return fmt.Errorf("tax amount must not be negative: %v", r.TaxAmount)
	}
	if r.TaxAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaMarineExposure) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateGrossWeightKg(r *EmeaMarineExposure) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *EmeaMarineExposure) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateVoyageRef(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateContactEmail(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateSettlementDate(r *EmeaMarineExposure) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2006, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateCancelledFlag(r *EmeaMarineExposure) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateExposureNo2(r *EmeaMarineExposure) error {
	if strings.TrimSpace(r.ExposureNo) == "" {
		return fmt.Errorf("exposure no is required")
	}
	if len(r.ExposureNo) > 12 {
		return fmt.Errorf("exposure no exceeds 12 characters")
	}
	return nil
}

