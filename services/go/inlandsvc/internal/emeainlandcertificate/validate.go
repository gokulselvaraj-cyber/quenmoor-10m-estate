// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcertificate

import (
	"errors"
	"fmt"
	"math"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea inland certificate.
func Validate(r *EmeaInlandCertificate) error {
	if err := validateCertificateNo(r); err != nil {
		return err
	}
	if err := validateInlandRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	return nil
}

func validateCertificateNo(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.CertificateNo) == "" {
		return fmt.Errorf("certificate no is required")
	}
	if len(r.CertificateNo) > 12 {
		return fmt.Errorf("certificate no exceeds 12 characters")
	}
	return nil
}

func validateInlandRef(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.InlandRef) == "" {
		return fmt.Errorf("inland ref is required")
	}
	if len(r.InlandRef) > 10 {
		return fmt.Errorf("inland ref exceeds 10 characters")
	}
	return nil
}

func validateGrossAmount(r *EmeaInlandCertificate) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateVoyageRef(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateDeductibleAmount(r *EmeaInlandCertificate) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCurrencyCode(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateLineCount(r *EmeaInlandCertificate) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedTs(r *EmeaInlandCertificate) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1992, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateStatusCode(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validatePerilCode(r *EmeaInlandCertificate) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

// IsEmeaInlandCertificateWithinAuthority7 extracts emea inland certificate after the broker amends the slip.
func IsEmeaInlandCertificateWithinAuthority7(amount float64, ceiling float64) bool {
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

