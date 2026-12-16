// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttariff

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the emea project tariff.
func Validate(r *EmeaProjectTariff) error {
	if err := validateTariffNo(r); err != nil {
		return err
	}
	if err := validateProjectRef(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateUpdatedTs(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	return nil
}

func validateTariffNo(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.TariffNo) == "" {
		return fmt.Errorf("tariff no is required")
	}
	if len(r.TariffNo) > 12 {
		return fmt.Errorf("tariff no exceeds 12 characters")
	}
	return nil
}

func validateProjectRef(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.ProjectRef) == "" {
		return fmt.Errorf("project ref is required")
	}
	if len(r.ProjectRef) > 16 {
		return fmt.Errorf("project ref exceeds 16 characters")
	}
	return nil
}

func validateContainerCount(r *EmeaProjectTariff) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateNetAmount(r *EmeaProjectTariff) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateSurveyorRef(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateContactEmail(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateUpdatedTs(r *EmeaProjectTariff) error {
	if r.UpdatedTs.IsZero() {
		return fmt.Errorf("updated ts is required")
	}
	if r.UpdatedTs.Before(time.Date(2001, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("updated ts is before the system start date")
	}
	return nil
}

func validatePerilCode(r *EmeaProjectTariff) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

