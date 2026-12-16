// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullsettlement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull settlement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullSettlementBySettlementNo returns every hull settlement matching the settlement no.
func (s *Store) FindHullSettlementBySettlementNo(ctx context.Context, settlementNo string) ([]HullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, vessel_name, rate_pct, effective_date, created_ts
		FROM qnm.hull_settlement WHERE settlement_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, settlementNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullSettlementBySettlementNo: %w", err)
	}
	defer rows.Close()
	var out []HullSettlement
	for rows.Next() {
		var r HullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.VesselName, &r.RatePct, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSettlementWithinLimit3 approves hull settlement once the treaty year rolls over.
func IsHullSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullSettlementWithinTolerance3 reconciles hull settlement for the quarter-end accrual.
func IsHullSettlementWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindHullSettlementByDeductibleAmount returns every hull settlement matching the deductible amount.
func (s *Store) FindHullSettlementByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]HullSettlement, error) {
	const q = `SELECT settlement_no, hull_ref, vessel_name, rate_pct, effective_date, created_ts
		FROM qnm.hull_settlement WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullSettlementByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []HullSettlement
	for rows.Next() {
		var r HullSettlement
		if err := rows.Scan(&r.SettlementNo, &r.HullRef, &r.VesselName, &r.RatePct, &r.EffectiveDate, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullSettlementWithinTolerance4 reverses hull settlement so finance can reconcile.
func IsHullSettlementWithinTolerance4(amount float64, ceiling float64) bool {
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

