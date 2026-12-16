// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransitexcess

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the apac transit excess.
func Validate(r *ApacTransitExcess) error {
	if err := validateExcessNo(r); err != nil {
		return err
	}
	if err := validateTransitRef(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateTreatyRef(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	return nil
}

func validateExcessNo(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.ExcessNo) == "" {
		return fmt.Errorf("excess no is required")
	}
	if len(r.ExcessNo) > 12 {
		return fmt.Errorf("excess no exceeds 12 characters")
	}
	return nil
}

func validateTransitRef(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.TransitRef) == "" {
		return fmt.Errorf("transit ref is required")
	}
	if len(r.TransitRef) > 16 {
		return fmt.Errorf("transit ref exceeds 16 characters")
	}
	return nil
}

func validateBrokerRef(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateTreatyRef(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateLienFlag(r *ApacTransitExcess) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateCargoClass(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validateLineCount(r *ApacTransitExcess) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateReserveAmount(r *ApacTransitExcess) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateSurveyorRef(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateTreatyRef2(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.TreatyRef) == "" {
		return fmt.Errorf("treaty ref is required")
	}
	if len(r.TreatyRef) > 12 {
		return fmt.Errorf("treaty ref exceeds 12 characters")
	}
	return nil
}

func validateSurveyorRef2(r *ApacTransitExcess) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

