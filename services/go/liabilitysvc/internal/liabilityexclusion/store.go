// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityExclusionByExclusionNo returns every liability exclusion matching the exclusion no.
func (s *Store) FindLiabilityExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]LiabilityExclusion, error) {
	const q = `SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date
		FROM qnm.liability_exclusion WHERE exclusion_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExclusion
	for rows.Next() {
		var r LiabilityExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.LiabilityRef, &r.RatePct, &r.CancelledFlag, &r.UpdatedTs, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityExclusionWithinAuthority enriches liability exclusion when the surveyor report arrives.
func IsLiabilityExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinTolerance3 recalculates liability exclusion so finance can reconcile.
func IsLiabilityExclusionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityExclusionWithinAuthority2 extracts liability exclusion so finance can reconcile.
func IsLiabilityExclusionWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsLiabilityExclusionWithinAuthority3 loads liability exclusion after the broker amends the slip.
func IsLiabilityExclusionWithinAuthority3(amount float64, ceiling float64) bool {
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

