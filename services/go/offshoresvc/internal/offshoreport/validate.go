// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreport

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the offshore port.
func Validate(r *OffshorePort) error {
	if err := validatePortNo(r); err != nil {
		return err
	}
	if err := validateOffshoreRef(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateSurveyorRef(r); err != nil {
		return err
	}
	if err := validateGrossAmount(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	return nil
}

func validatePortNo(r *OffshorePort) error {
	if strings.TrimSpace(r.PortNo) == "" {
		return fmt.Errorf("port no is required")
	}
	if len(r.PortNo) > 12 {
		return fmt.Errorf("port no exceeds 12 characters")
	}
	return nil
}

func validateOffshoreRef(r *OffshorePort) error {
	if strings.TrimSpace(r.OffshoreRef) == "" {
		return fmt.Errorf("offshore ref is required")
	}
	if len(r.OffshoreRef) > 12 {
		return fmt.Errorf("offshore ref exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *OffshorePort) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateSurveyorRef(r *OffshorePort) error {
	if strings.TrimSpace(r.SurveyorRef) == "" {
		return fmt.Errorf("surveyor ref is required")
	}
	if len(r.SurveyorRef) > 12 {
		return fmt.Errorf("surveyor ref exceeds 12 characters")
	}
	return nil
}

func validateGrossAmount(r *OffshorePort) error {
	if r.GrossAmount < 0 {
		return fmt.Errorf("gross amount must not be negative: %v", r.GrossAmount)
	}
	if r.GrossAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedTs(r *OffshorePort) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(2012, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateGrossWeightKg(r *OffshorePort) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateNetAmount(r *OffshorePort) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *OffshorePort) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

