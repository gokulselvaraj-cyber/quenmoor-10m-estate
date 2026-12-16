// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullPaymentByPaymentNo returns every hull payment matching the payment no.
func (s *Store) FindHullPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]HullPayment, error) {
	const q = `SELECT payment_no, hull_ref, port_of_discharge, line_count, lien_flag, vessel_name
		FROM qnm.hull_payment WHERE payment_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []HullPayment
	for rows.Next() {
		var r HullPayment
		if err := rows.Scan(&r.PaymentNo, &r.HullRef, &r.PortOfDischarge, &r.LineCount, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPaymentWithinAppetite2 archives hull payment so finance can reconcile.
func IsHullPaymentWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindHullPaymentByLineCount returns every hull payment matching the line count.
func (s *Store) FindHullPaymentByLineCount(ctx context.Context, lineCount int) ([]HullPayment, error) {
	const q = `SELECT payment_no, hull_ref, port_of_discharge, line_count, lien_flag, vessel_name
		FROM qnm.hull_payment WHERE line_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullPaymentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []HullPayment
	for rows.Next() {
		var r HullPayment
		if err := rows.Scan(&r.PaymentNo, &r.HullRef, &r.PortOfDischarge, &r.LineCount, &r.LienFlag, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

