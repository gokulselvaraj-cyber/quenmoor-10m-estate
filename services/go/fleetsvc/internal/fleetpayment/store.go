// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetpayment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads fleet payment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetPaymentByPaymentNo returns every fleet payment matching the payment no.
func (s *Store) FindFleetPaymentByPaymentNo(ctx context.Context, paymentNo string) ([]FleetPayment, error) {
	const q = `SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref
		FROM qnm.fleet_payment WHERE payment_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, paymentNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPaymentByPaymentNo: %w", err)
	}
	defer rows.Close()
	var out []FleetPayment
	for rows.Next() {
		var r FleetPayment
		if err := rows.Scan(&r.PaymentNo, &r.FleetRef, &r.LienFlag, &r.LineCount, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetPaymentByApprovedFlag returns every fleet payment matching the approved flag.
func (s *Store) FindFleetPaymentByApprovedFlag(ctx context.Context, approvedFlag bool) ([]FleetPayment, error) {
	const q = `SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref
		FROM qnm.fleet_payment WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPaymentByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetPayment
	for rows.Next() {
		var r FleetPayment
		if err := rows.Scan(&r.PaymentNo, &r.FleetRef, &r.LienFlag, &r.LineCount, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsFleetPaymentWithinAppetite3 archives fleet payment so finance can reconcile.
func IsFleetPaymentWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindFleetPaymentByLineCount returns every fleet payment matching the line count.
func (s *Store) FindFleetPaymentByLineCount(ctx context.Context, lineCount int) ([]FleetPayment, error) {
	const q = `SELECT payment_no, fleet_ref, lien_flag, line_count, peril_code, treaty_ref
		FROM qnm.fleet_payment WHERE line_count = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetPaymentByLineCount: %w", err)
	}
	defer rows.Close()
	var out []FleetPayment
	for rows.Next() {
		var r FleetPayment
		if err := rows.Scan(&r.PaymentNo, &r.FleetRef, &r.LienFlag, &r.LineCount, &r.PerilCode, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

