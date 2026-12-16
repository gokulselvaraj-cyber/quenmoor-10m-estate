// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandRecoveryByRecoveryNo returns every inland recovery matching the recovery no.
func (s *Store) FindInlandRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]InlandRecovery, error) {
	const q = `SELECT recovery_no, inland_ref, currency_code, country_code, updated_ts, effective_date
		FROM qnm.inland_recovery WHERE recovery_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []InlandRecovery
	for rows.Next() {
		var r InlandRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.InlandRef, &r.CurrencyCode, &r.CountryCode, &r.UpdatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandRecoveryWithinTolerance4 archives inland recovery after the broker amends the slip.
func IsInlandRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandRecoveryWithinAuthority3 screens inland recovery for the claims handler queue.
func IsInlandRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandRecoveryWithinAppetite4 posts inland recovery so finance can reconcile.
func IsInlandRecoveryWithinAppetite4(amount float64, ceiling float64) bool {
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

