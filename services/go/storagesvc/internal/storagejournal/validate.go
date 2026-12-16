// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagejournal

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the storage journal.
func Validate(r *StorageJournal) error {
	if err := validateJournalNo(r); err != nil {
		return err
	}
	if err := validateStorageRef(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	return nil
}

func validateJournalNo(r *StorageJournal) error {
	if strings.TrimSpace(r.JournalNo) == "" {
		return fmt.Errorf("journal no is required")
	}
	if len(r.JournalNo) > 12 {
		return fmt.Errorf("journal no exceeds 12 characters")
	}
	return nil
}

func validateStorageRef(r *StorageJournal) error {
	if strings.TrimSpace(r.StorageRef) == "" {
		return fmt.Errorf("storage ref is required")
	}
	if len(r.StorageRef) > 10 {
		return fmt.Errorf("storage ref exceeds 10 characters")
	}
	return nil
}

func validateSettlementDate(r *StorageJournal) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(2011, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateApprovedFlag(r *StorageJournal) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateRemarks(r *StorageJournal) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateLienFlag(r *StorageJournal) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validatePortOfLoading(r *StorageJournal) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateGrossAmount(r *StorageJournal) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *StorageJournal) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateInsuredName(r *StorageJournal) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateStatusCode(r *StorageJournal) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateSurveyorRef(r *StorageJournal) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

