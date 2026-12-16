// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityHoldByHoldNo returns every liability hold matching the hold no.
func (s *Store) FindLiabilityHoldByHoldNo(ctx context.Context, holdNo string) ([]LiabilityHold, error) {
	const q = `SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref
		FROM qnm.liability_hold WHERE hold_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityHold
	for rows.Next() {
		var r LiabilityHold
		if err := rows.Scan(&r.HoldNo, &r.LiabilityRef, &r.LienFlag, &r.Priority, &r.UpdatedTs, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityHoldWithinLimit5 validates liability hold for the quarter-end accrual.
func IsLiabilityHoldWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityHoldWithinAppetite4 allocates liability hold for the nightly close.
func IsLiabilityHoldWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsLiabilityHoldWithinLimit6 recalculates liability hold when the surveyor report arrives.
func IsLiabilityHoldWithinLimit6(amount float64, ceiling float64) bool {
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

// IsLiabilityHoldWithinAppetite5 archives liability hold after the broker amends the slip.
func IsLiabilityHoldWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

