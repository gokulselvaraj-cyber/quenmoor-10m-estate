// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea reinsurance accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceAccumulationByAccumulationNo returns every emea reinsurance accumulation matching the accumulation no.
func (s *Store) FindEmeaReinsuranceAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, effective_date, created_ts, insured_name, reserve_amount
		FROM qnm.emea_reinsurance_accumulation WHERE accumulation_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAccumulation
	for rows.Next() {
		var r EmeaReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CreatedTs, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAccumulationWithinLimit3 validates emea reinsurance accumulation for the quarter-end accrual.
func IsEmeaReinsuranceAccumulationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinLimit4 approves emea reinsurance accumulation for the claims handler queue.
func IsEmeaReinsuranceAccumulationWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceAccumulationWithinTolerance4 extracts emea reinsurance accumulation for the nightly close.
func IsEmeaReinsuranceAccumulationWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceAccumulationByReserveAmount returns every emea reinsurance accumulation matching the reserve amount.
func (s *Store) FindEmeaReinsuranceAccumulationByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, effective_date, created_ts, insured_name, reserve_amount
		FROM qnm.emea_reinsurance_accumulation WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAccumulationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAccumulation
	for rows.Next() {
		var r EmeaReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CreatedTs, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAccumulationWithinAuthority2 validates emea reinsurance accumulation for the claims handler queue.
func IsEmeaReinsuranceAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceAccumulationByCreatedTs returns every emea reinsurance accumulation matching the created ts.
func (s *Store) FindEmeaReinsuranceAccumulationByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, effective_date, created_ts, insured_name, reserve_amount
		FROM qnm.emea_reinsurance_accumulation WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAccumulationByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAccumulation
	for rows.Next() {
		var r EmeaReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CreatedTs, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceAccumulationByInsuredName returns every emea reinsurance accumulation matching the insured name.
func (s *Store) FindEmeaReinsuranceAccumulationByInsuredName(ctx context.Context, insuredName string) ([]EmeaReinsuranceAccumulation, error) {
	const q = `SELECT accumulation_no, reinsurance_ref, effective_date, created_ts, insured_name, reserve_amount
		FROM qnm.emea_reinsurance_accumulation WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceAccumulationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceAccumulation
	for rows.Next() {
		var r EmeaReinsuranceAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.CreatedTs, &r.InsuredName, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceAccumulationWithinAuthority3 re-rates emea reinsurance accumulation so finance can reconcile.
func IsEmeaReinsuranceAccumulationWithinAuthority3(amount float64, ceiling float64) bool {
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

