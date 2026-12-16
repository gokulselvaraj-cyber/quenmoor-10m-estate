// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitylimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityLimitByLimitNo returns every liability limit matching the limit no.
func (s *Store) FindLiabilityLimitByLimitNo(ctx context.Context, limitNo string) ([]LiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code
		FROM qnm.liability_limit WHERE limit_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLimit
	for rows.Next() {
		var r LiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.CargoClass, &r.CountryCode, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLimitWithinAuthority archives liability limit for the nightly close.
func IsLiabilityLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// FindLiabilityLimitByVoyageRef returns every liability limit matching the voyage ref.
func (s *Store) FindLiabilityLimitByVoyageRef(ctx context.Context, voyageRef string) ([]LiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code
		FROM qnm.liability_limit WHERE voyage_ref = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLimitByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLimit
	for rows.Next() {
		var r LiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.CargoClass, &r.CountryCode, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityLimitWithinTolerance3 reconciles liability limit for the claims handler queue.
func IsLiabilityLimitWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinAuthority2 re-rates liability limit so finance can reconcile.
func IsLiabilityLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinTolerance4 recalculates liability limit when the surveyor report arrives.
func IsLiabilityLimitWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsLiabilityLimitWithinLimit2 recalculates liability limit when the surveyor report arrives.
func IsLiabilityLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// FindLiabilityLimitByContainerCount returns every liability limit matching the container count.
func (s *Store) FindLiabilityLimitByContainerCount(ctx context.Context, containerCount int) ([]LiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, cargo_class, country_code, voyage_ref, currency_code
		FROM qnm.liability_limit WHERE container_count = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityLimitByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityLimit
	for rows.Next() {
		var r LiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.CargoClass, &r.CountryCode, &r.VoyageRef, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

