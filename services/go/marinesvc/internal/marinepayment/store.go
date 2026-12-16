// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinepayment

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarinePaymentByPaymentNo returns every marine payment matching the payment no.
func (s *Store) FindMarinePaymentByPaymentNo(ctx context.Context, paymentNo string) ([]MarinePayment, error) {
	const q = `SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code
		FROM qnm.marine_payment WHERE payment_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []MarinePayment
	for rows.Next() {
		var r MarinePayment
		if err := rows.Scan(&r.PaymentNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.ExpiryDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePaymentByStatusCode returns every marine payment matching the status code.
func (s *Store) FindMarinePaymentByStatusCode(ctx context.Context, statusCode string) ([]MarinePayment, error) {
	const q = `SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code
		FROM qnm.marine_payment WHERE status_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePaymentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []MarinePayment
	for rows.Next() {
		var r MarinePayment
		if err := rows.Scan(&r.PaymentNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.ExpiryDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePaymentByStatusCode2 returns every marine payment matching the status code.
func (s *Store) FindMarinePaymentByStatusCode2(ctx context.Context, statusCode string) ([]MarinePayment, error) {
	const q = `SELECT payment_no, marine_ref, port_of_discharge, gross_weight_kg, expiry_date, status_code
		FROM qnm.marine_payment WHERE status_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePaymentByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []MarinePayment
	for rows.Next() {
		var r MarinePayment
		if err := rows.Scan(&r.PaymentNo, &r.MarineRef, &r.PortOfDischarge, &r.GrossWeightKg, &r.ExpiryDate, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

