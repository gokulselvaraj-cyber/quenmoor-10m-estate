// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsuranceaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceAccumulationByAccumulationNo returns every reinsurance accumulation matching the accumulation no.
func (s *Store) FindReinsuranceAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]ReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks
		FROM qnm.reinsurance_accumulation WHERE accumulation_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAccumulation
	for rows.Next() {
		var r ReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.CountryCode, &r.TreatyRef, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceAccumulationByPortOfLoading returns every reinsurance accumulation matching the port of loading.
func (s *Store) FindReinsuranceAccumulationByPortOfLoading(ctx context.Context, portOfLoading string) ([]ReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks
		FROM qnm.reinsurance_accumulation WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAccumulationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAccumulation
	for rows.Next() {
		var r ReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.CountryCode, &r.TreatyRef, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceAccumulationWithinAppetite3 posts reinsurance accumulation for the nightly close.
func IsReinsuranceAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindReinsuranceAccumulationByTreatyRef returns every reinsurance accumulation matching the treaty ref.
func (s *Store) FindReinsuranceAccumulationByTreatyRef(ctx context.Context, treatyRef string) ([]ReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks
		FROM qnm.reinsurance_accumulation WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAccumulationByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAccumulation
	for rows.Next() {
		var r ReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.CountryCode, &r.TreatyRef, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceAccumulationByPortOfLoading2 returns every reinsurance accumulation matching the port of loading.
func (s *Store) FindReinsuranceAccumulationByPortOfLoading2(ctx context.Context, portOfLoading string) ([]ReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks
		FROM qnm.reinsurance_accumulation WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceAccumulationByPortOfLoading2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceAccumulation
	for rows.Next() {
		var r ReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.CountryCode, &r.TreatyRef, &r.RatePct, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

