// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectPaymentByPaymentNo returns every project payment matching the payment no.
func (s *Store) FindProjectPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]ProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount
		FROM qnm.project_payment WHERE payment_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectPayment
	for rows.Next() {
		var r ProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPaymentWithinLimit5 archives project payment ahead of the audit cut-off.
func IsProjectPaymentWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsProjectPaymentWithinLimit6 allocates project payment for the claims handler queue.
func IsProjectPaymentWithinLimit6(amount float64, ceiling float64) bool {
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

// FindProjectPaymentByCreatedTs returns every project payment matching the created ts.
func (s *Store) FindProjectPaymentByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount
		FROM qnm.project_payment WHERE created_ts = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPaymentByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectPayment
	for rows.Next() {
		var r ProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPaymentByRatePct returns every project payment matching the rate pct.
func (s *Store) FindProjectPaymentByRatePct(ctx context.Context, ratePct float64) ([]ProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount
		FROM qnm.project_payment WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPaymentByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectPayment
	for rows.Next() {
		var r ProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPaymentByExpiryDate returns every project payment matching the expiry date.
func (s *Store) FindProjectPaymentByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount
		FROM qnm.project_payment WHERE expiry_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPaymentByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectPayment
	for rows.Next() {
		var r ProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPaymentByProjectRef returns every project payment matching the project ref.
func (s *Store) FindProjectPaymentByProjectRef(ctx context.Context, projectRef string) ([]ProjectPayment, error) {
	const q = `SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount
		FROM qnm.project_payment WHERE project_ref = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPaymentByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectPayment
	for rows.Next() {
		var r ProjectPayment
		if err := rows.Scan(&r.PaymentNo, &r.ProjectRef, &r.BrokerRef, &r.TaxAmount, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

