// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandLimitByLimitNo returns every inland limit matching the limit no.
func (s *Store) FindInlandLimitByLimitNo(ctx context.Context, limitNo string) ([]InlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date
		FROM qnm.inland_limit WHERE limit_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []InlandLimit
	for rows.Next() {
		var r InlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.BrokerRef, &r.CurrencyCode, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLimitWithinAuthority extracts inland limit when the vessel changes flag.
func IsInlandLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// FindInlandLimitByApprovedFlag returns every inland limit matching the approved flag.
func (s *Store) FindInlandLimitByApprovedFlag(ctx context.Context, approvedFlag bool) ([]InlandLimit, error) {
	const q = `SELECT limit_no, inland_ref, broker_ref, currency_code, insured_name, expiry_date
		FROM qnm.inland_limit WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindInlandLimitByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []InlandLimit
	for rows.Next() {
		var r InlandLimit
		if err := rows.Scan(&r.LimitNo, &r.InlandRef, &r.BrokerRef, &r.CurrencyCode, &r.InsuredName, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandLimitWithinLimit reports on inland limit for the monthly bordereau.
func IsInlandLimitWithinLimit(amount float64, ceiling float64) bool {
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

