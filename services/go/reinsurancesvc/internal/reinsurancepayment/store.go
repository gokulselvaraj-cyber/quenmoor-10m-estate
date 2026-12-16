// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancepayment

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads reinsurance payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsurancePaymentByPaymentNo returns every reinsurance payment matching the payment no.
func (s *Store) FindReinsurancePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]ReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount
		FROM qnm.reinsurance_payment WHERE payment_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePayment
	for rows.Next() {
		var r ReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.PerilCode, &r.ReserveAmount, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePaymentByPerilCode returns every reinsurance payment matching the peril code.
func (s *Store) FindReinsurancePaymentByPerilCode(ctx context.Context, perilCode string) ([]ReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount
		FROM qnm.reinsurance_payment WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePaymentByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePayment
	for rows.Next() {
		var r ReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.PerilCode, &r.ReserveAmount, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePaymentByCargoClass returns every reinsurance payment matching the cargo class.
func (s *Store) FindReinsurancePaymentByCargoClass(ctx context.Context, cargoClass string) ([]ReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount
		FROM qnm.reinsurance_payment WHERE cargo_class = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePaymentByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePayment
	for rows.Next() {
		var r ReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.PerilCode, &r.ReserveAmount, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsurancePaymentByCreatedBy returns every reinsurance payment matching the created by.
func (s *Store) FindReinsurancePaymentByCreatedBy(ctx context.Context, createdBy string) ([]ReinsurancePayment, error) {
	const q = `SELECT payment_no, reinsurance_ref, peril_code, reserve_amount, created_by, deductible_amount
		FROM qnm.reinsurance_payment WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsurancePaymentByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ReinsurancePayment
	for rows.Next() {
		var r ReinsurancePayment
		if err := rows.Scan(&r.PaymentNo, &r.ReinsuranceRef, &r.PerilCode, &r.ReserveAmount, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

