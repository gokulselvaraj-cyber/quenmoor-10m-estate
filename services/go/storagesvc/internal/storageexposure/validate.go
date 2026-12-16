// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageexposure

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the storage exposure.
func Validate(r *StorageExposure) error {
	if err := validateExposureNo(r); err != nil {
		return err
	}
	if err := validateStorageRef(r); err != nil {
		return err
	}
	if err := validatePortOfLoading(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateEffectiveDate(r); err != nil {
		return err
	}
	if err := validateCountryCode(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	return nil
}

func validateExposureNo(r *StorageExposure) error {
	if strings.TrimSpace(r.ExposureNo) == "" {
		return fmt.Errorf("exposure no is required")
	}
	if len(r.ExposureNo) > 12 {
		return fmt.Errorf("exposure no exceeds 12 characters")
	}
	return nil
}

func validateStorageRef(r *StorageExposure) error {
	if strings.TrimSpace(r.StorageRef) == "" {
		return fmt.Errorf("storage ref is required")
	}
	if len(r.StorageRef) > 10 {
		return fmt.Errorf("storage ref exceeds 10 characters")
	}
	return nil
}

func validatePortOfLoading(r *StorageExposure) error {
	if strings.TrimSpace(r.PortOfLoading) == "" {
		return fmt.Errorf("port of loading is required")
	}
	if len(r.PortOfLoading) > 5 {
		return fmt.Errorf("port of loading exceeds 5 characters")
	}
	return nil
}

func validateVesselName(r *StorageExposure) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

func validateContactEmail(r *StorageExposure) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validatePriority(r *StorageExposure) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *StorageExposure) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateEffectiveDate(r *StorageExposure) error {
	if r.EffectiveDate.IsZero() {
		return fmt.Errorf("effective date is required")
	}
	if r.EffectiveDate.Before(time.Date(2006, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("effective date is before the system start date")
	}
	return nil
}

func validateCountryCode(r *StorageExposure) error {
	if strings.TrimSpace(r.CountryCode) == "" {
		return fmt.Errorf("country code is required")
	}
	if len(r.CountryCode) > 2 {
		return fmt.Errorf("country code exceeds 2 characters")
	}
	return nil
}

func validateInsuredName(r *StorageExposure) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateCreatedBy(r *StorageExposure) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

