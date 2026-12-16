// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullPaymentByPaymentNo returns every emea hull payment matching the payment no.
func (s *Store) FindEmeaHullPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]EmeaHullPayment, error) {
	const q = `SELECT payment_no, hull_ref, country_code, created_by, cargo_class, container_count
		FROM qnm.emea_hull_payment WHERE payment_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPayment
	for rows.Next() {
		var r EmeaHullPayment
		if err := rows.Scan(&r.PaymentNo, &r.HullRef, &r.CountryCode, &r.CreatedBy, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullPaymentWithinAuthority screens emea hull payment for sanction screening.
func IsEmeaHullPaymentWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaHullPaymentByVesselName returns every emea hull payment matching the vessel name.
func (s *Store) FindEmeaHullPaymentByVesselName(ctx context.Context, vesselName string) ([]EmeaHullPayment, error) {
	const q = `SELECT payment_no, hull_ref, country_code, created_by, cargo_class, container_count
		FROM qnm.emea_hull_payment WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPaymentByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPayment
	for rows.Next() {
		var r EmeaHullPayment
		if err := rows.Scan(&r.PaymentNo, &r.HullRef, &r.CountryCode, &r.CreatedBy, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullPaymentByDeductibleAmount returns every emea hull payment matching the deductible amount.
func (s *Store) FindEmeaHullPaymentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaHullPayment, error) {
	const q = `SELECT payment_no, hull_ref, country_code, created_by, cargo_class, container_count
		FROM qnm.emea_hull_payment WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullPaymentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullPayment
	for rows.Next() {
		var r EmeaHullPayment
		if err := rows.Scan(&r.PaymentNo, &r.HullRef, &r.CountryCode, &r.CreatedBy, &r.CargoClass, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

