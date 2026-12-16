// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineperil

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarinePerilByPerilNo returns every marine peril matching the peril no.
func (s *Store) FindMarinePerilByPerilNo(ctx context.Context, perilNo string) ([]MarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count
		FROM qnm.marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []MarinePeril
	for rows.Next() {
		var r MarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.RatePct, &r.SettlementDate, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePerilByPerilNo2 returns every marine peril matching the peril no.
func (s *Store) FindMarinePerilByPerilNo2(ctx context.Context, perilNo string) ([]MarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count
		FROM qnm.marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []MarinePeril
	for rows.Next() {
		var r MarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.RatePct, &r.SettlementDate, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarinePerilByTaxAmount returns every marine peril matching the tax amount.
func (s *Store) FindMarinePerilByTaxAmount(ctx context.Context, taxAmount float64) ([]MarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count
		FROM qnm.marine_peril WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarinePerilByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []MarinePeril
	for rows.Next() {
		var r MarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.RatePct, &r.SettlementDate, &r.VesselName, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

