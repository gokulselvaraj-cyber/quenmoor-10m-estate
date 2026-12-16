// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullaudit

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea hull audit.
func Validate(r *EmeaHullAudit) error {
	if err := validateAuditNo(r); err != nil {
		return err
	}
	if err := validateHullRef(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	return nil
}

func validateAuditNo(r *EmeaHullAudit) error {
	if strings.TrimSpace(r.AuditNo) == "" {
		return fmt.Errorf("audit no is required")
	}
	if len(r.AuditNo) > 12 {
		return fmt.Errorf("audit no exceeds 12 characters")
	}
	return nil
}

func validateHullRef(r *EmeaHullAudit) error {
	if strings.TrimSpace(r.HullRef) == "" {
		return fmt.Errorf("hull ref is required")
	}
	if len(r.HullRef) > 16 {
		return fmt.Errorf("hull ref exceeds 16 characters")
	}
	return nil
}

func validateCancelledFlag(r *EmeaHullAudit) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateApprovedFlag(r *EmeaHullAudit) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateCreatedBy(r *EmeaHullAudit) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaHullAudit) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateVoyageRef(r *EmeaHullAudit) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validateLineCount(r *EmeaHullAudit) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossAmount(r *EmeaHullAudit) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossWeightKg(r *EmeaHullAudit) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

