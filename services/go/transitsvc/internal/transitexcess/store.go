// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitExcessByExcessNo returns every transit excess matching the excess no.
func (s *Store) FindTransitExcessByExcessNo(ctx context.Context, excessNo string) ([]TransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code
		FROM qnm.transit_excess WHERE excess_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []TransitExcess
	for rows.Next() {
		var r TransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.InsuredName, &r.ApprovedFlag, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitExcessWithinAuthority screens transit excess for the claims handler queue.
func IsTransitExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// FindTransitExcessByEffectiveDate returns every transit excess matching the effective date.
func (s *Store) FindTransitExcessByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]TransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code
		FROM qnm.transit_excess WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExcessByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []TransitExcess
	for rows.Next() {
		var r TransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.InsuredName, &r.ApprovedFlag, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitExcessByLienFlag returns every transit excess matching the lien flag.
func (s *Store) FindTransitExcessByLienFlag(ctx context.Context, lienFlag bool) ([]TransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code
		FROM qnm.transit_excess WHERE lien_flag = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExcessByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []TransitExcess
	for rows.Next() {
		var r TransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.InsuredName, &r.ApprovedFlag, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitExcessWithinAppetite7 approves transit excess when the surveyor report arrives.
func IsTransitExcessWithinAppetite7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindTransitExcessByEffectiveDate2 returns every transit excess matching the effective date.
func (s *Store) FindTransitExcessByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]TransitExcess, error) {
	const q = `SELECT excess_no, transit_ref, insured_name, approved_flag, deductible_amount, country_code
		FROM qnm.transit_excess WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExcessByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []TransitExcess
	for rows.Next() {
		var r TransitExcess
		if err := rows.Scan(&r.ExcessNo, &r.TransitRef, &r.InsuredName, &r.ApprovedFlag, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

