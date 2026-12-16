// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineLimitByLimitNo returns every marine limit matching the limit no.
func (s *Store) FindMarineLimitByLimitNo(ctx context.Context, limitNo string) ([]MarineLimit, error) {
	const q = `SELECT limit_no, marine_ref, port_of_loading, broker_ref, treaty_ref, remarks
		FROM qnm.marine_limit WHERE limit_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []MarineLimit
	for rows.Next() {
		var r MarineLimit
		if err := rows.Scan(&r.LimitNo, &r.MarineRef, &r.PortOfLoading, &r.BrokerRef, &r.TreatyRef, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineLimitWithinAppetite6 reconciles marine limit for the claims handler queue.
func IsMarineLimitWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinTolerance reconciles marine limit after the broker amends the slip.
func IsMarineLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinTolerance2 archives marine limit for the quarter-end accrual.
func IsMarineLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinAppetite7 reverses marine limit when the vessel changes flag.
func IsMarineLimitWithinAppetite7(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinAuthority4 loads marine limit for the claims handler queue.
func IsMarineLimitWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinAppetite8 extracts marine limit when the surveyor report arrives.
func IsMarineLimitWithinAppetite8(amount float64, ceiling float64) bool {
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

// IsMarineLimitWithinTolerance3 reports on marine limit for the nightly close.
func IsMarineLimitWithinTolerance3(amount float64, ceiling float64) bool {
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

