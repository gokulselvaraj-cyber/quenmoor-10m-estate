// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereserve

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea marine reserve.
func Validate(r *EmeaMarineReserve) error {
	if err := validateReserveNo(r); err != nil {
		return err
	}
	if err := validateMarineRef(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateCancelledFlag(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	return nil
}

func validateReserveNo(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.ReserveNo) == "" {
		return fmt.Errorf("reserve no is required")
	}
	if len(r.ReserveNo) > 12 {
		return fmt.Errorf("reserve no exceeds 12 characters")
	}
	return nil
}

func validateMarineRef(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.MarineRef) == "" {
		return fmt.Errorf("marine ref is required")
	}
	if len(r.MarineRef) > 10 {
		return fmt.Errorf("marine ref exceeds 10 characters")
	}
	return nil
}

func validateCurrencyCode(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateContainerCount(r *EmeaMarineReserve) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateVoyageRef(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validatePerilCode(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateSurveyorRef(r *EmeaMarineReserve) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateCancelledFlag(r *EmeaMarineReserve) error {
	_ = r.CancelledFlag // flags are always valid
	return nil
}

func validateLienFlag(r *EmeaMarineReserve) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

