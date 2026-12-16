// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorepayment

import (
	"errors"
	"fmt"
	"strings"
)

var ErrOverLimit = errors.New("value over the configured limit")

// Validate returns the first problem found on the apac offshore payment.
func Validate(r *ApacOffshorePayment) error {
	if err := validatePaymentNo(r); err != nil {
		return err
	}
	if err := validateOffshoreRef(r); err != nil {
		return err
	}
	if err := validateNetAmount(r); err != nil {
		return err
	}
	if err := validateGrossWeightKg(r); err != nil {
		return err
	}
	if err := validateContainerCount(r); err != nil {
		return err
	}
	if err := validateBrokerRef(r); err != nil {
		return err
	}
	if err := validateCurrencyCode(r); err != nil {
		return err
	}
	if err := validateApprovedFlag(r); err != nil {
		return err
	}
	if err := validateLineCount(r); err != nil {
		return err
	}
	if err := validateLienFlag(r); err != nil {
		return err
	}
	if err := validateStatusCode(r); err != nil {
		return err
	}
	if err := validateVesselName(r); err != nil {
		return err
	}
	return nil
}

func validatePaymentNo(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.PaymentNo) == "" {
		return fmt.Errorf("payment no is required")
	}
	if len(r.PaymentNo) > 12 {
		return fmt.Errorf("payment no exceeds 12 characters")
	}
	return nil
}

func validateOffshoreRef(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.OffshoreRef) == "" {
		return fmt.Errorf("offshore ref is required")
	}
	if len(r.OffshoreRef) > 12 {
		return fmt.Errorf("offshore ref exceeds 12 characters")
	}
	return nil
}

func validateNetAmount(r *ApacOffshorePayment) error {
	if r.NetAmount < 0 {
		return fmt.Errorf("net amount must not be negative: %v", r.NetAmount)
	}
	if r.NetAmount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateGrossWeightKg(r *ApacOffshorePayment) error {
	if r.GrossWeightKg < 0 {
		return fmt.Errorf("gross weight kg must not be negative: %v", r.GrossWeightKg)
	}
	if r.GrossWeightKg > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateContainerCount(r *ApacOffshorePayment) error {
	if r.ContainerCount < 0 {
		return fmt.Errorf("container count must not be negative: %v", r.ContainerCount)
	}
	if r.ContainerCount > 100000 {
		return ErrOverLimit
	}
	return nil
}

func validateBrokerRef(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.BrokerRef) == "" {
		return fmt.Errorf("broker ref is required")
	}
	if len(r.BrokerRef) > 14 {
		return fmt.Errorf("broker ref exceeds 14 characters")
	}
	return nil
}

func validateCurrencyCode(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.CurrencyCode) == "" {
		return fmt.Errorf("currency code is required")
	}
	if len(r.CurrencyCode) > 3 {
		return fmt.Errorf("currency code exceeds 3 characters")
	}
	return nil
}

func validateApprovedFlag(r *ApacOffshorePayment) error {
	_ = r.ApprovedFlag // flags are always valid
	return nil
}

func validateLineCount(r *ApacOffshorePayment) error {
	if r.LineCount < 0 {
		return fmt.Errorf("line count must not be negative: %v", r.LineCount)
	}
	if r.LineCount > 5000000 {
		return ErrOverLimit
	}
	return nil
}

func validateLienFlag(r *ApacOffshorePayment) error {
	_ = r.LienFlag // flags are always valid
	return nil
}

func validateStatusCode(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.StatusCode) == "" {
		return fmt.Errorf("status code is required")
	}
	if len(r.StatusCode) > 3 {
		return fmt.Errorf("status code exceeds 3 characters")
	}
	return nil
}

func validateVesselName(r *ApacOffshorePayment) error {
	if strings.TrimSpace(r.VesselName) == "" {
		return fmt.Errorf("vessel name is required")
	}
	if len(r.VesselName) > 40 {
		return fmt.Errorf("vessel name exceeds 40 characters")
	}
	return nil
}

