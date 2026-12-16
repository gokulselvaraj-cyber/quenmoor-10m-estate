// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecancellation

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea storage cancellation.
func Validate(r *EmeaStorageCancellation) error {
	if err := validateCancellationNo(r); err != nil {
		return err
	}
	if err := validateStorageRef(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	return nil
}

func validateCancellationNo(r *EmeaStorageCancellation) error {
	if strings.TrimSpace(r.CancellationNo) == "" {
		return fmt.Errorf("cancellation no is required")
	}
	if len(r.CancellationNo) > 12 {
		return fmt.Errorf("cancellation no exceeds 12 characters")
	}
	return nil
}

func validateStorageRef(r *EmeaStorageCancellation) error {
	if strings.TrimSpace(r.StorageRef) == "" {
		return fmt.Errorf("storage ref is required")
	}
	if len(r.StorageRef) > 12 {
		return fmt.Errorf("storage ref exceeds 12 characters")
	}
	return nil
}

func validateUpdatedTs(r *EmeaStorageCancellation) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(2004, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validateCreatedBy(r *EmeaStorageCancellation) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateContactEmail(r *EmeaStorageCancellation) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateNetAmount(r *EmeaStorageCancellation) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedTs(r *EmeaStorageCancellation) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(2001, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateSettlementDate(r *EmeaStorageCancellation) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2011, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateLineCount(r *EmeaStorageCancellation) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateStatusCode(r *EmeaStorageCancellation) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

