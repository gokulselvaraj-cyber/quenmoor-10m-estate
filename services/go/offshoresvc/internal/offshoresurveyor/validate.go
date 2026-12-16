// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresurveyor

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the offshore surveyor.
func Validate(r *OffshoreSurveyor) error {
	if err := validateSurveyorNo(r); err != nil {
		return err
	}
	if err := validateOffshoreRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateCreatedBy(r); err != nil {
		return err
	}
	if err := validateInsuredName(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateDeductibleAmount(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	return nil
}

func validateSurveyorNo(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.SurveyorNo) == "" {
		return fmt.Errorf("surveyor no is required")
	}
	if len(r.SurveyorNo) > 12 {
		return fmt.Errorf("surveyor no exceeds 12 characters")
	}
	return nil
}

func validateOffshoreRef(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.OffshoreRef) == "" {
		return fmt.Errorf("offshore ref is required")
	}
	if len(r.OffshoreRef) > 16 {
		return fmt.Errorf("offshore ref exceeds 16 characters")
	}
	return nil
}

func validateLineCount(r *OffshoreSurveyor) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateContainerCount(r *OffshoreSurveyor) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateCreatedBy(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.CreatedBy) == "" {
		return fmt.Errorf("created by is required")
	}
	if len(r.CreatedBy) > 12 {
		return fmt.Errorf("created by exceeds 12 characters")
	}
	return nil
}

func validateInsuredName(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.InsuredName) == "" {
		return fmt.Errorf("insured name is required")
	}
	if len(r.InsuredName) > 60 {
		return fmt.Errorf("insured name exceeds 60 characters")
	}
	return nil
}

func validateGrossAmount(r *OffshoreSurveyor) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateTreatyRef(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateCargoClass(r *OffshoreSurveyor) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateLienFlag(r *OffshoreSurveyor) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateReserveAmount(r *OffshoreSurveyor) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateDeductibleAmount(r *OffshoreSurveyor) error {
	if r.DeductibleAmount < 0 {
		return fmt.Errorf("deductible amount must not be negative: %v", r.DeductibleAmount)
	}
	if r.DeductibleAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateExpiryDate(r *OffshoreSurveyor) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(1998, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

