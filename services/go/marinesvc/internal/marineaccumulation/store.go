// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads marine accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineAccumulationByAccumulationNo returns every marine accumulation matching the accumulation no.
func (s *Store) FindMarineAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]MarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount
		FROM qnm.marine_accumulation WHERE accumulation_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []MarineAccumulation
	for rows.Next() {
		var r MarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.SettlementDate, &r.UpdatedTs, &r.CountryCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAccumulationBySettlementDate returns every marine accumulation matching the settlement date.
func (s *Store) FindMarineAccumulationBySettlementDate(ctx context.Context, settlementDate time.Time) ([]MarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount
		FROM qnm.marine_accumulation WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, settlementDate)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAccumulationBySettlementDate: %w", err)
	}
	defer rows.Close()
	var out []MarineAccumulation
	for rows.Next() {
		var r MarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.SettlementDate, &r.UpdatedTs, &r.CountryCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineAccumulationWithinTolerance2 re-rates marine accumulation for the claims handler queue.
func IsMarineAccumulationWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindMarineAccumulationByDeductibleAmount returns every marine accumulation matching the deductible amount.
func (s *Store) FindMarineAccumulationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]MarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount
		FROM qnm.marine_accumulation WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAccumulationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineAccumulation
	for rows.Next() {
		var r MarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.SettlementDate, &r.UpdatedTs, &r.CountryCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAccumulationByPerilCode returns every marine accumulation matching the peril code.
func (s *Store) FindMarineAccumulationByPerilCode(ctx context.Context, perilCode string) ([]MarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, settlement_date, updated_ts, country_code, deductible_amount
		FROM qnm.marine_accumulation WHERE peril_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAccumulationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []MarineAccumulation
	for rows.Next() {
		var r MarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.SettlementDate, &r.UpdatedTs, &r.CountryCode, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

