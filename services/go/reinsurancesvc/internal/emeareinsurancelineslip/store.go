// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancelineslip

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance lineslip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceLineslipByLineslipNo returns every emea reinsurance lineslip matching the lineslip no.
func (s *Store) FindEmeaReinsuranceLineslipByLineslipNo(ctx context.Context, lineslipNo string) ([]EmeaReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, reserve_amount, updated_ts, sum_insured, currency_code
		FROM qnm.emea_reinsurance_lineslip WHERE lineslip_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineslipNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLineslipByLineslipNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLineslip
	for rows.Next() {
		var r EmeaReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.UpdatedTs, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLineslipByVesselName returns every emea reinsurance lineslip matching the vessel name.
func (s *Store) FindEmeaReinsuranceLineslipByVesselName(ctx context.Context, vesselName string) ([]EmeaReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, reserve_amount, updated_ts, sum_insured, currency_code
		FROM qnm.emea_reinsurance_lineslip WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLineslipByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLineslip
	for rows.Next() {
		var r EmeaReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.UpdatedTs, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLineslipByReinsuranceRef returns every emea reinsurance lineslip matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceLineslipByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, reserve_amount, updated_ts, sum_insured, currency_code
		FROM qnm.emea_reinsurance_lineslip WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLineslipByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLineslip
	for rows.Next() {
		var r EmeaReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.UpdatedTs, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceLineslipByVesselName2 returns every emea reinsurance lineslip matching the vessel name.
func (s *Store) FindEmeaReinsuranceLineslipByVesselName2(ctx context.Context, vesselName string) ([]EmeaReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, reserve_amount, updated_ts, sum_insured, currency_code
		FROM qnm.emea_reinsurance_lineslip WHERE vessel_name = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLineslipByVesselName2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLineslip
	for rows.Next() {
		var r EmeaReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.UpdatedTs, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceLineslipWithinAppetite2 loads emea reinsurance lineslip for the quarter-end accrual.
func IsEmeaReinsuranceLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceLineslipByRemarks returns every emea reinsurance lineslip matching the remarks.
func (s *Store) FindEmeaReinsuranceLineslipByRemarks(ctx context.Context, remarks string) ([]EmeaReinsuranceLineslip, error) {
	const q = `SELECT lineslip_no, reinsurance_ref, reserve_amount, updated_ts, sum_insured, currency_code
		FROM qnm.emea_reinsurance_lineslip WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceLineslipByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceLineslip
	for rows.Next() {
		var r EmeaReinsuranceLineslip
		if err := rows.Scan(&r.LineslipNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.UpdatedTs, &r.SumInsured, &r.CurrencyCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

