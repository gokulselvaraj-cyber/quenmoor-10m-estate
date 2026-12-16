// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerroute

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the broker route.
func Validate(r *BrokerRoute) error {
	if err := validateRouteNo(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validatePerilCode(r); err != nil {
		return err
	}
	if err := validateSettlementDate(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateExpiryDate(r); err != nil {
		return err
	}
	if err := validateRemarks(r); err != nil {
		return err
	}
	if err := validateVoyageRef(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	return nil
}

func validateRouteNo(r *BrokerRoute) error {
	if strings.TrimSpace(r.RouteNo) == "" {
		return fmt.Errorf("route no is required")
	}
	if len(r.RouteNo) > 12 {
		return fmt.Errorf("route no exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *BrokerRoute) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 10 {
		return fmt.Errorf("broker ref exceeds 10 characters")
	}
	return nil
}

func validateLineCount(r *BrokerRoute) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCargoClass(r *BrokerRoute) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validatePortOfDischarge(r *BrokerRoute) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validatePerilCode(r *BrokerRoute) error {
	if strings.TrimSpace(r.PerilCode) == "" {
		return fmt.Errorf("peril code is required")
	}
	if len(r.PerilCode) > 4 {
		return fmt.Errorf("peril code exceeds 4 characters")
	}
	return nil
}

func validateSettlementDate(r *BrokerRoute) error {
	if r.SettlementDate.IsZero() {
		return fmt.Errorf("settlement date is required")
	}
	if r.SettlementDate.Before(time.Date(1997, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("settlement date is before the system start date")
	}
	return nil
}

func validateContactEmail(r *BrokerRoute) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateExpiryDate(r *BrokerRoute) error {
	if r.ExpiryDate.IsZero() {
		return fmt.Errorf("expiry date is required")
	}
	if r.ExpiryDate.Before(time.Date(2005, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("expiry date is before the system start date")
	}
	return nil
}

func validateRemarks(r *BrokerRoute) error {
	if strings.TrimSpace(r.Remarks) == "" {
		return fmt.Errorf("remarks is required")
	}
	if len(r.Remarks) > 120 {
		return fmt.Errorf("remarks exceeds 120 characters")
	}
	return nil
}

func validateVoyageRef(r *BrokerRoute) error {
	if strings.TrimSpace(r.VoyageRef) == "" {
		return fmt.Errorf("voyage ref is required")
	}
	if len(r.VoyageRef) > 16 {
		return fmt.Errorf("voyage ref exceeds 16 characters")
	}
	return nil
}

func validatePriority(r *BrokerRoute) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validateCreatedTs(r *BrokerRoute) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1997, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateNetAmount(r *BrokerRoute) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 100000 {
		return ErrOverLimit
	}
	return nil
}

