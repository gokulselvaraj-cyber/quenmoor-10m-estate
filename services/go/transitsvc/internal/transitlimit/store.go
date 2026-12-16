// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitlimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitLimitByLimitNo returns every transit limit matching the limit no.
func (s *Store) FindTransitLimitByLimitNo(ctx context.Context, limitNo string) ([]TransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity
		FROM qnm.transit_limit WHERE limit_no = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []TransitLimit
	for rows.Next() {
		var r TransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.SettlementDate, &r.SumInsured, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitLimitByContactEmail returns every transit limit matching the contact email.
func (s *Store) FindTransitLimitByContactEmail(ctx context.Context, contactEmail string) ([]TransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity
		FROM qnm.transit_limit WHERE contact_email = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLimitByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []TransitLimit
	for rows.Next() {
		var r TransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.SettlementDate, &r.SumInsured, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitLimitByStatusCode returns every transit limit matching the status code.
func (s *Store) FindTransitLimitByStatusCode(ctx context.Context, statusCode string) ([]TransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity
		FROM qnm.transit_limit WHERE status_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLimitByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []TransitLimit
	for rows.Next() {
		var r TransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.SettlementDate, &r.SumInsured, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitLimitWithinAppetite3 reverses transit limit for the nightly close.
func IsTransitLimitWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindTransitLimitByStatusCode2 returns every transit limit matching the status code.
func (s *Store) FindTransitLimitByStatusCode2(ctx context.Context, statusCode string) ([]TransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity
		FROM qnm.transit_limit WHERE status_code = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLimitByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []TransitLimit
	for rows.Next() {
		var r TransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.SettlementDate, &r.SumInsured, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitLimitByInsuredName returns every transit limit matching the insured name.
func (s *Store) FindTransitLimitByInsuredName(ctx context.Context, insuredName string) ([]TransitLimit, error) {
	const q = `SELECT limit_no, transit_ref, settlement_date, sum_insured, treaty_ref, quantity
		FROM qnm.transit_limit WHERE insured_name = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindTransitLimitByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []TransitLimit
	for rows.Next() {
		var r TransitLimit
		if err := rows.Scan(&r.LimitNo, &r.TransitRef, &r.SettlementDate, &r.SumInsured, &r.TreatyRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitLimitWithinTolerance4 validates transit limit for the quarter-end accrual.
func IsTransitLimitWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitLimitWithinLimit4 reports on transit limit after the broker amends the slip.
func IsTransitLimitWithinLimit4(amount float64, ceiling float64) bool {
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

