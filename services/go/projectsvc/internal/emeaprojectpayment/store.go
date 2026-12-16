// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectPaymentByPaymentNo returns every emea project payment matching the payment no.
func (s *Store) FindEmeaProjectPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE payment_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPaymentByProjectRef returns every emea project payment matching the project ref.
func (s *Store) FindEmeaProjectPaymentByProjectRef(ctx context.Context, projectRef string) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPaymentByGrossAmount returns every emea project payment matching the gross amount.
func (s *Store) FindEmeaProjectPaymentByGrossAmount(ctx context.Context, grossAmount float64) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE gross_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectPaymentByCountryCode returns every emea project payment matching the country code.
func (s *Store) FindEmeaProjectPaymentByCountryCode(ctx context.Context, countryCode string) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE country_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPaymentWithinAppetite2 screens emea project payment ahead of the audit cut-off.
func IsEmeaProjectPaymentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaProjectPaymentWithinAuthority reverses emea project payment ahead of the audit cut-off.
func IsEmeaProjectPaymentWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaProjectPaymentByDeductibleAmount returns every emea project payment matching the deductible amount.
func (s *Store) FindEmeaProjectPaymentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectPaymentWithinAppetite3 recalculates emea project payment for sanction screening.
func IsEmeaProjectPaymentWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaProjectPaymentBySumInsured returns every emea project payment matching the sum insured.
func (s *Store) FindEmeaProjectPaymentBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, deductible_amount, expiry_date, port_of_loading, broker_ref
		FROM qnm.emea_project_payment WHERE sum_insured = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectPaymentBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectPayment
	for rows.Next() {
		var r EmeaProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.DeductibleAmount, &r.ExpiryDate, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

