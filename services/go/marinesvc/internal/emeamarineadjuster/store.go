// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineAdjusterByAdjusterNo returns every emea marine adjuster matching the adjuster no.
func (s *Store) FindEmeaMarineAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaMarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, tax_amount, line_count, sum_insured, rate_pct
		FROM qnm.emea_marine_adjuster WHERE adjuster_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAdjuster
	for rows.Next() {
		var r EmeaMarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.TaxAmount, &r.LineCount, &r.SumInsured, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineAdjusterWithinAuthority7 loads emea marine adjuster for the claims handler queue.
func IsEmeaMarineAdjusterWithinAuthority7(amount float64, ceiling float64) bool {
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

// IsEmeaMarineAdjusterWithinAuthority8 approves emea marine adjuster before it reaches the ledger.
func IsEmeaMarineAdjusterWithinAuthority8(amount float64, ceiling float64) bool {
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

