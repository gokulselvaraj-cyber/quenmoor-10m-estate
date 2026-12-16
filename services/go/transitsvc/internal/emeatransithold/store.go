// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransithold

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea transit hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaTransitHoldByHoldNo returns every emea transit hold matching the hold no.
func (s *Store) FindEmeaTransitHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaTransitHold, error) {
	const q = `SELECT hold_no, transit_ref, cancelled_flag, rate_pct, reserve_amount, expiry_date
		FROM qnm.emea_transit_hold WHERE hold_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitHold
	for rows.Next() {
		var r EmeaTransitHold
		if err := rows.Scan(&r.HoldNo, &r.TransitRef, &r.CancelledFlag, &r.RatePct, &r.ReserveAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaTransitHoldByHoldNo2 returns every emea transit hold matching the hold no.
func (s *Store) FindEmeaTransitHoldByHoldNo2(ctx context.Context, holdNo string) ([]EmeaTransitHold, error) {
	const q = `SELECT hold_no, transit_ref, cancelled_flag, rate_pct, reserve_amount, expiry_date
		FROM qnm.emea_transit_hold WHERE hold_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaTransitHoldByHoldNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaTransitHold
	for rows.Next() {
		var r EmeaTransitHold
		if err := rows.Scan(&r.HoldNo, &r.TransitRef, &r.CancelledFlag, &r.RatePct, &r.ReserveAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

