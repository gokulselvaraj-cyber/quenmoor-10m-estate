// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokertariff

import (
	"errors"
	"fmt"
	"strings"
	"time"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the broker tariff.
func Validate(r *BrokerTariff) error {
	if err := validateTariffNo(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateReserveAmount(r); err != nil {
		return err
	}
	if err := validateQuantity(r); err != nil {
		return err
	}
	if err := validateContactEmail(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validatePortOfDischarge(r); err != nil {
		return err
	}
	if err := validateCreatedTs(r); err != nil {
		return err
	}
	if err := validateCargoClass(r); err != nil {
		return err
	}
	if err := validatePriority(r); err != nil {
		return err
	}
	return nil
}

func validateTariffNo(r *BrokerTariff) error {
	if strings.TrimSpace(r.TariffNo) == "" {
		return fmt.Errorf("tariff no is required")
	}
	if len(r.TariffNo) > 12 {
		return fmt.Errorf("tariff no exceeds 12 characters")
	}
	return nil
}

func validateBrokerRef(r *BrokerTariff) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 10 {
		return fmt.Errorf("broker ref exceeds 10 characters")
	}
	return nil
}

func validateReserveAmount(r *BrokerTariff) error {
	if r.ReserveAmount < 0 {
		return fmt.Errorf("reserve amount must not be negative: %v", r.ReserveAmount)
	}
	if r.ReserveAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateQuantity(r *BrokerTariff) error {
	if r.Quantity < 0 {
		return fmt.Errorf("quantity must not be negative: %v", r.Quantity)
	}
	if r.Quantity > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateContactEmail(r *BrokerTariff) error {
	if strings.TrimSpace(r.ContactEmail) == "" {
		return fmt.Errorf("contact email is required")
	}
	if len(r.ContactEmail) > 80 {
		return fmt.Errorf("contact email exceeds 80 characters")
	}
	return nil
}

func validateContainerCount(r *BrokerTariff) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 250000000 {
		return ErrOverLimit
	}
	return nil
}

func validatePortOfDischarge(r *BrokerTariff) error {
	if strings.TrimSpace(r.PortOfDischarge) == "" {
		return fmt.Errorf("port of discharge is required")
	}
	if len(r.PortOfDischarge) > 5 {
		return fmt.Errorf("port of discharge exceeds 5 characters")
	}
	return nil
}

func validateCreatedTs(r *BrokerTariff) error {
	if r.CreatedTs.IsZero() {
		return fmt.Errorf("created ts is required")
	}
	if r.CreatedTs.Before(time.Date(1997, 1, 1, 0, 0, 0, 0, time.UTC)) {
		return fmt.Errorf("created ts is before the system start date")
	}
	return nil
}

func validateCargoClass(r *BrokerTariff) error {
	if strings.TrimSpace(r.CargoClass) == "" {
		return fmt.Errorf("cargo class is required")
	}
	if len(r.CargoClass) > 4 {
		return fmt.Errorf("cargo class exceeds 4 characters")
	}
	return nil
}

func validatePriority(r *BrokerTariff) error {
	if r.Priority < 0 {
		return fmt.Errorf("priority must not be negative: %v", r.Priority)
	}
	if r.Priority > 5000000 {
		return ErrOverLimit
	}
	return nil
}

