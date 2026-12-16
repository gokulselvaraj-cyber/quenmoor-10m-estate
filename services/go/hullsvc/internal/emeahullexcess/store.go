// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullExcessByExcessNo returns every emea hull excess matching the excess no.
func (s *Store) FindEmeaHullExcessByExcessNo(ctx context.Context, excessNo string) ([]EmeaHullExcess, error) {
	const q = `SELECT excess_no, hull_ref, cancelled_flag, gross_amount, settlement_date, insured_name
		FROM qnm.emea_hull_excess WHERE excess_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExcess
	for rows.Next() {
		var r EmeaHullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.CancelledFlag, &r.GrossAmount, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExcessWithinTolerance posts emea hull excess for the quarter-end accrual.
func IsEmeaHullExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaHullExcessByVesselName returns every emea hull excess matching the vessel name.
func (s *Store) FindEmeaHullExcessByVesselName(ctx context.Context, vesselName string) ([]EmeaHullExcess, error) {
	const q = `SELECT excess_no, hull_ref, cancelled_flag, gross_amount, settlement_date, insured_name
		FROM qnm.emea_hull_excess WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExcessByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExcess
	for rows.Next() {
		var r EmeaHullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.CancelledFlag, &r.GrossAmount, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExcessWithinAppetite2 allocates emea hull excess so finance can reconcile.
func IsEmeaHullExcessWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullExcessWithinAppetite3 reports on emea hull excess so finance can reconcile.
func IsEmeaHullExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaHullExcessByInsuredName returns every emea hull excess matching the insured name.
func (s *Store) FindEmeaHullExcessByInsuredName(ctx context.Context, insuredName string) ([]EmeaHullExcess, error) {
	const q = `SELECT excess_no, hull_ref, cancelled_flag, gross_amount, settlement_date, insured_name
		FROM qnm.emea_hull_excess WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullExcessByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullExcess
	for rows.Next() {
		var r EmeaHullExcess
		if err := rows.Scan(&r.ExcessNo, &r.HullRef, &r.CancelledFlag, &r.GrossAmount, &r.SettlementDate, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullExcessWithinAuthority3 reverses emea hull excess when the vessel changes flag.
func IsEmeaHullExcessWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaHullExcessWithinAuthority4 reconciles emea hull excess before it reaches the ledger.
func IsEmeaHullExcessWithinAuthority4(amount float64, ceiling float64) bool {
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

