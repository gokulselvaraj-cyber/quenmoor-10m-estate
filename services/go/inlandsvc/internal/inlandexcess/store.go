// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandExcessByExcessNo returns every inland excess matching the excess no.
func (s *Store) FindInlandExcessByExcessNo(ctx context.Context, excessNo string) ([]InlandExcess, error) {
	const q = `SELECT excess_no, inland_ref, country_code, remarks, broker_ref, expiry_date
		FROM qnm.inland_excess WHERE excess_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []InlandExcess
	for rows.Next() {
		var r InlandExcess
		if err := rows.Scan(&r.ExcessNo, &r.InlandRef, &r.CountryCode, &r.Remarks, &r.BrokerRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandExcessWithinAppetite3 reports on inland excess for the quarter-end accrual.
func IsInlandExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindInlandExcessByExcessNo2 returns every inland excess matching the excess no.
func (s *Store) FindInlandExcessByExcessNo2(ctx context.Context, excessNo string) ([]InlandExcess, error) {
	const q = `SELECT excess_no, inland_ref, country_code, remarks, broker_ref, expiry_date
		FROM qnm.inland_excess WHERE excess_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandExcessByExcessNo2: %w", err)
	}
	defer rows.Close()
	var out []InlandExcess
	for rows.Next() {
		var r InlandExcess
		if err := rows.Scan(&r.ExcessNo, &r.InlandRef, &r.CountryCode, &r.Remarks, &r.BrokerRef, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

