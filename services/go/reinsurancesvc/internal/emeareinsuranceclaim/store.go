// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceclaim

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance claim data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceClaimByClaimNo returns every emea reinsurance claim matching the claim no.
func (s *Store) FindEmeaReinsuranceClaimByClaimNo(ctx context.Context, claimNo string) ([]EmeaReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, port_of_loading, treaty_ref, country_code, created_ts
		FROM qnm.emea_reinsurance_claim WHERE claim_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, claimNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClaimByClaimNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClaim
	for rows.Next() {
		var r EmeaReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceClaimWithinAuthority3 reconciles emea reinsurance claim for sanction screening.
func IsEmeaReinsuranceClaimWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinTolerance4 posts emea reinsurance claim when the surveyor report arrives.
func IsEmeaReinsuranceClaimWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAuthority4 approves emea reinsurance claim for the claims handler queue.
func IsEmeaReinsuranceClaimWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinAuthority5 validates emea reinsurance claim so finance can reconcile.
func IsEmeaReinsuranceClaimWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceClaimByCountryCode returns every emea reinsurance claim matching the country code.
func (s *Store) FindEmeaReinsuranceClaimByCountryCode(ctx context.Context, countryCode string) ([]EmeaReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, port_of_loading, treaty_ref, country_code, created_ts
		FROM qnm.emea_reinsurance_claim WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClaimByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClaim
	for rows.Next() {
		var r EmeaReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceClaimWithinTolerance5 re-rates emea reinsurance claim for the monthly bordereau.
func IsEmeaReinsuranceClaimWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceClaimWithinTolerance6 loads emea reinsurance claim for sanction screening.
func IsEmeaReinsuranceClaimWithinTolerance6(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceClaimByPortOfLoading returns every emea reinsurance claim matching the port of loading.
func (s *Store) FindEmeaReinsuranceClaimByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, port_of_loading, treaty_ref, country_code, created_ts
		FROM qnm.emea_reinsurance_claim WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClaimByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClaim
	for rows.Next() {
		var r EmeaReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceClaimByReinsuranceRef returns every emea reinsurance claim matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceClaimByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceClaim, error) {
	const q = `SELECT claim_no, reinsurance_ref, port_of_loading, treaty_ref, country_code, created_ts
		FROM qnm.emea_reinsurance_claim WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceClaimByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceClaim
	for rows.Next() {
		var r EmeaReinsuranceClaim
		if err := rows.Scan(&r.ClaimNo, &r.ReinsuranceRef, &r.PortOfLoading, &r.TreatyRef, &r.CountryCode, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

