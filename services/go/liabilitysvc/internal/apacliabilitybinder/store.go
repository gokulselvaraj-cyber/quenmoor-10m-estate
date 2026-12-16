// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitybinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityBinderByBinderNo returns every apac liability binder matching the binder no.
func (s *Store) FindApacLiabilityBinderByBinderNo(ctx context.Context, binderNo string) ([]ApacLiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, country_code, expiry_date, rate_pct, remarks
		FROM qnm.apac_liability_binder WHERE binder_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBinder
	for rows.Next() {
		var r ApacLiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.CountryCode, &r.ExpiryDate, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityBinderWithinAuthority4 recalculates apac liability binder once the treaty year rolls over.
func IsApacLiabilityBinderWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindApacLiabilityBinderByLiabilityRef returns every apac liability binder matching the liability ref.
func (s *Store) FindApacLiabilityBinderByLiabilityRef(ctx context.Context, liabilityRef string) ([]ApacLiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, country_code, expiry_date, rate_pct, remarks
		FROM qnm.apac_liability_binder WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, liabilityRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBinderByLiabilityRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBinder
	for rows.Next() {
		var r ApacLiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.CountryCode, &r.ExpiryDate, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityBinderWithinTolerance6 reconciles apac liability binder for the nightly close.
func IsApacLiabilityBinderWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsApacLiabilityBinderWithinAuthority5 approves apac liability binder when the surveyor report arrives.
func IsApacLiabilityBinderWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindApacLiabilityBinderByPortOfDischarge returns every apac liability binder matching the port of discharge.
func (s *Store) FindApacLiabilityBinderByPortOfDischarge(ctx context.Context, portOfDischarge string) ([]ApacLiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, country_code, expiry_date, rate_pct, remarks
		FROM qnm.apac_liability_binder WHERE port_of_discharge = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfDischarge)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBinderByPortOfDischarge: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBinder
	for rows.Next() {
		var r ApacLiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.CountryCode, &r.ExpiryDate, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

