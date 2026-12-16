// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitybinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityBinderByBinderNo returns every emea liability binder matching the binder no.
func (s *Store) FindEmeaLiabilityBinderByBinderNo(ctx context.Context, binderNo string) ([]EmeaLiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, updated_ts, rate_pct, port_of_loading, broker_ref
		FROM qnm.emea_liability_binder WHERE binder_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityBinder
	for rows.Next() {
		var r EmeaLiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.UpdatedTs, &r.RatePct, &r.PortOfLoading, &r.BrokerRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityBinderWithinAuthority8 reconciles emea liability binder for the quarter-end accrual.
func IsEmeaLiabilityBinderWithinAuthority8(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityBinderWithinTolerance2 flags emea liability binder after the broker amends the slip.
func IsEmeaLiabilityBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

