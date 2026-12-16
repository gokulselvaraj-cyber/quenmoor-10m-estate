// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandPerilByPerilNo returns every emea inland peril matching the peril no.
func (s *Store) FindEmeaInlandPerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaInlandPeril, error) {
	const q = `SELECT peril_no, inland_ref, quantity, remarks, deductible_amount, rate_pct
		FROM qnm.emea_inland_peril WHERE peril_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandPeril
	for rows.Next() {
		var r EmeaInlandPeril
		if err := rows.Scan(&r.PerilNo, &r.InlandRef, &r.Quantity, &r.Remarks, &r.DeductibleAmount, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandPerilWithinTolerance2 validates emea inland peril when the surveyor report arrives.
func IsEmeaInlandPerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPerilWithinLimit3 extracts emea inland peril when the surveyor report arrives.
func IsEmeaInlandPerilWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

