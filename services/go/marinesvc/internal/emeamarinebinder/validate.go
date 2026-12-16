// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinebinder

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea marine binder.
func Validate(r *EmeaMarineBinder) error {
	if err := validateBinderNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateSumInsured(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	return nil
}

func validateBinderNo(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.BinderNo) == "" {
		return fmt.Errorf("binder no is required")
	}
	if len(r.BinderNo) > 12 {
		return fmt.Errorf("binder no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 12 {
		return fmt.Errorf("marine ref exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateUpdatedTs(r *EmeaMarineBinder) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(1996, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateSumInsured(r *EmeaMarineBinder) error {
	if r.SumInsured < 0 {
		return fmt.Errorf("sum insured must not be negative: %v", r.SumInsured)
	}
	if r.SumInsured > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateEffectiveDate(r *EmeaMarineBinder) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(1994, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateVesselName(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validatePriority(r *EmeaMarineBinder) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *EmeaMarineBinder) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(1991, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validatePerilCode(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateCancelledFlag(r *EmeaMarineBinder) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateExpiryDate(r *EmeaMarineBinder) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(2007, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validatePortOfDischarge(r *EmeaMarineBinder) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateCreatedTs(r *EmeaMarineBinder) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1993, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

