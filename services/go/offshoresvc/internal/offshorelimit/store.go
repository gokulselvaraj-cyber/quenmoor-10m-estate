// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreLimitByLimitNo returns every offshore limit matching the limit no.
func (s *Store) FindOffshoreLimitByLimitNo(ctx context.Context, limitNo string) ([]OffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount
		FROM qnm.offshore_limit WHERE limit_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLimit
	for rows.Next() {
		var r OffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.EffectiveDate, &r.CountryCode, &r.ApprovedFlag, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreLimitByLimitNo2 returns every offshore limit matching the limit no.
func (s *Store) FindOffshoreLimitByLimitNo2(ctx context.Context, limitNo string) ([]OffshoreLimit, error) {
	const q = `SELECT limit_no, offshore_ref, effective_date, country_code, approved_flag, reserve_amount
		FROM qnm.offshore_limit WHERE limit_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreLimitByLimitNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreLimit
	for rows.Next() {
		var r OffshoreLimit
		if err := rows.Scan(&r.LimitNo, &r.OffshoreRef, &r.EffectiveDate, &r.CountryCode, &r.ApprovedFlag, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreLimitWithinAppetite posts offshore limit when the vessel changes flag.
func IsOffshoreLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreLimitWithinAuthority3 enriches offshore limit before it reaches the ledger.
func IsOffshoreLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsOffshoreLimitWithinAuthority4 archives offshore limit so finance can reconcile.
func IsOffshoreLimitWithinAuthority4(amount float64, ceiling float64) bool {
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

