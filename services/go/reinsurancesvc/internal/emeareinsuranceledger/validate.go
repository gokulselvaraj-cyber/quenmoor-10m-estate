// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceledger

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea reinsurance ledger.
func Validate(r *EmeaReinsuranceLedger) error {
	if err := validateLedgerNo(r); err != nil {
		return err
	}
	if err := validateReinsuranceRef(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	return nil
}

func validateLedgerNo(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.LedgerNo) == "" {
		return fmt.Errorf("ledger no is required")
	}
	if len(r.LedgerNo) > 12 {
		return fmt.Errorf("ledger no exceeds 12 characters")
	}
	return nil
}

func validateReinsuranceRef(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.ReinsuranceRef) == "" {
		return fmt.Errorf("reinsurance ref is required")
	}
	if len(r.ReinsuranceRef) > 10 {
		return fmt.Errorf("reinsurance ref exceeds 10 characters")
	}
	return nil
}

func validateLienFlag(r *EmeaReinsuranceLedger) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateTreatyRef(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateSurveyorRef(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateEffectiveDate(r *EmeaReinsuranceLedger) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2009, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCreatedTs(r *EmeaReinsuranceLedger) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1994, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validatePortOfLoading(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaReinsuranceLedger) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCancelledFlag(r *EmeaReinsuranceLedger) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateBrokerRef(r *EmeaReinsuranceLedger) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateQuantity(r *EmeaReinsuranceLedger) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 5000000 {
		return ErrOverLimit
	}
	return nil
}

