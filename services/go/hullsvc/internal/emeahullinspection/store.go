// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullInspectionByInspectionNo returns every emea hull inspection matching the inspection no.
func (s *Store) FindEmeaHullInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]EmeaHullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, cargo_class, created_ts, tax_amount, currency_code
		FROM qnm.emea_hull_inspection WHERE inspection_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInspection
	for rows.Next() {
		var r EmeaHullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.CargoClass, &r.CreatedTs, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullInspectionWithinAppetite3 posts emea hull inspection before it reaches the ledger.
func IsEmeaHullInspectionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaHullInspectionWithinAppetite4 flags emea hull inspection so finance can reconcile.
func IsEmeaHullInspectionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinAppetite5 flags emea hull inspection for sanction screening.
func IsEmeaHullInspectionWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinLimit4 re-rates emea hull inspection before it reaches the ledger.
func IsEmeaHullInspectionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaHullInspectionWithinAuthority2 re-rates emea hull inspection for the claims handler queue.
func IsEmeaHullInspectionWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaHullInspectionByCancelledFlag returns every emea hull inspection matching the cancelled flag.
func (s *Store) FindEmeaHullInspectionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullInspection, error) {
	const q = `SELECT inspection_no, hull_ref, cargo_class, created_ts, tax_amount, currency_code
		FROM qnm.emea_hull_inspection WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullInspectionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullInspection
	for rows.Next() {
		var r EmeaHullInspection
		if err := rows.Scan(&r.InspectionNo, &r.HullRef, &r.CargoClass, &r.CreatedTs, &r.TaxAmount, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

