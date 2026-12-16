// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinedocument

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea marine document.
func Validate(r *EmeaMarineDocument) error {
	if err := validateDocumentNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	return nil
}

func validateDocumentNo(r *EmeaMarineDocument) error {
	if strings.TrimSpace(r.DocumentNo) == "" {
		return fmt.Errorf("document no is required")
	}
	if len(r.DocumentNo) > 12 {
		return fmt.Errorf("document no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *EmeaMarineDocument) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 12 {
		return fmt.Errorf("marine ref exceeds 12 characters")
	}
	return nil
}

func validateUpdatedTs(r *EmeaMarineDocument) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(1993, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateLienFlag(r *EmeaMarineDocument) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateCargoClass(r *EmeaMarineDocument) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateQuantity(r *EmeaMarineDocument) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSettlementDate(r *EmeaMarineDocument) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2003, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateContainerCount(r *EmeaMarineDocument) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateApprovedFlag(r *EmeaMarineDocument) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateNetAmount(r *EmeaMarineDocument) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateInsuredName(r *EmeaMarineDocument) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validatePriority(r *EmeaMarineDocument) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 5000000 {
		return ErrOverLimit
	}
	return nil
}

