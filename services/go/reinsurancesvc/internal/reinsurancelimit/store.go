// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancelimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceLimitByLimitNo returns every reinsurance limit matching the limit no.
func (s *Store) FindReinsuranceLimitByLimitNo(ctx context.Context, limitNo string) ([]ReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount
		FROM qnm.reinsurance_limit WHERE limit_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLimit
	for rows.Next() {
		var r ReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceLimitWithinAuthority approves reinsurance limit for the nightly close.
func IsReinsuranceLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// IsReinsuranceLimitWithinAppetite6 reconciles reinsurance limit for the nightly close.
func IsReinsuranceLimitWithinAppetite6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindReinsuranceLimitByEffectiveDate returns every reinsurance limit matching the effective date.
func (s *Store) FindReinsuranceLimitByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount
		FROM qnm.reinsurance_limit WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLimitByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLimit
	for rows.Next() {
		var r ReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceLimitByReinsuranceRef returns every reinsurance limit matching the reinsurance ref.
func (s *Store) FindReinsuranceLimitByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceLimit, error) {
	const q = `SELECT limit_no, reinsurance_ref, voyage_ref, port_of_discharge, created_by, deductible_amount
		FROM qnm.reinsurance_limit WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceLimitByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceLimit
	for rows.Next() {
		var r ReinsuranceLimit
		if err := rows.Scan(&r.LimitNo, &r.ReinsuranceRef, &r.VoyageRef, &r.PortOfDischarge, &r.CreatedBy, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

