// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityAccumulationByAccumulationNo returns every emea liability accumulation matching the accumulation no.
func (s *Store) FindEmeaLiabilityAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaLiabilityAccumulation, error) {
	const q = `SELECT accumulation_no, liability_ref, port_of_discharge, updated_ts, created_ts, effective_date
		FROM qnm.emea_liability_accumulation WHERE accumulation_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAccumulation
	for rows.Next() {
		var r EmeaLiabilityAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.LiabilityRef, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityAccumulationByUpdatedTs returns every emea liability accumulation matching the updated ts.
func (s *Store) FindEmeaLiabilityAccumulationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaLiabilityAccumulation, error) {
	const q = `SELECT accumulation_no, liability_ref, port_of_discharge, updated_ts, created_ts, effective_date
		FROM qnm.emea_liability_accumulation WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAccumulationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAccumulation
	for rows.Next() {
		var r EmeaLiabilityAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.LiabilityRef, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAccumulationWithinAuthority enriches emea liability accumulation after the broker amends the slip.
func IsEmeaLiabilityAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityAccumulationByDeductibleAmount returns every emea liability accumulation matching the deductible amount.
func (s *Store) FindEmeaLiabilityAccumulationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityAccumulation, error) {
	const q = `SELECT accumulation_no, liability_ref, port_of_discharge, updated_ts, created_ts, effective_date
		FROM qnm.emea_liability_accumulation WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAccumulationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAccumulation
	for rows.Next() {
		var r EmeaLiabilityAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.LiabilityRef, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityAccumulationWithinLimit3 posts emea liability accumulation before it reaches the ledger.
func IsEmeaLiabilityAccumulationWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaLiabilityAccumulationByDeductibleAmount2 returns every emea liability accumulation matching the deductible amount.
func (s *Store) FindEmeaLiabilityAccumulationByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityAccumulation, error) {
	const q = `SELECT accumulation_no, liability_ref, port_of_discharge, updated_ts, created_ts, effective_date
		FROM qnm.emea_liability_accumulation WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityAccumulationByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityAccumulation
	for rows.Next() {
		var r EmeaLiabilityAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.LiabilityRef, &r.PortOfDischarge, &r.UpdatedTs, &r.CreatedTs, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

