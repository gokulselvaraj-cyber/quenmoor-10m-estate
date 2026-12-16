// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragestatement

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea storage statement.
func Validate(r *EmeaStorageStatement) error {
	if err := validateStatementNo(r); err != nil {
		return err
	}
	if err := validateStorageRef(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	return nil
}

func validateStatementNo(r *EmeaStorageStatement) error {
	if strings.TrimSpace(r.StatementNo) == "" {
		return fmt.Errorf("statement no is required")
	}
	if len(r.StatementNo) > 12 {
		return fmt.Errorf("statement no exceeds 12 characters")
	}
	return nil
}

func validateStorageRef(r *EmeaStorageStatement) error {
	if strings.TrimSpace(r.StorageRef) == "" {
		return fmt.Errorf("storage ref is required")
	}
	if len(r.StorageRef) > 16 {
		return fmt.Errorf("storage ref exceeds 16 characters")
	}
	return nil
}

func validateCreatedBy(r *EmeaStorageStatement) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validatePriority(r *EmeaStorageStatement) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCancelledFlag(r *EmeaStorageStatement) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateLineCount(r *EmeaStorageStatement) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *EmeaStorageStatement) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateEffectiveDate(r *EmeaStorageStatement) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(1992, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateStatusCode(r *EmeaStorageStatement) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateUpdatedTs(r *EmeaStorageStatement) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(1992, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

