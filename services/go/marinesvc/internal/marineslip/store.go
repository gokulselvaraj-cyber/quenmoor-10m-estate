// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineslip

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads marine slip data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineSlipBySlipNo returns every marine slip matching the slip no.
func (s *Store) FindMarineSlipBySlipNo(ctx context.Context, slipNo string) ([]MarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name
		FROM qnm.marine_slip WHERE slip_no = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSlipBySlipNo: %w", err)
	}
	defer rows.Close()
	var out []MarineSlip
	for rows.Next() {
		var r MarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.RatePct, &r.VoyageRef, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineSlipByLineCount returns every marine slip matching the line count.
func (s *Store) FindMarineSlipByLineCount(ctx context.Context, lineCount int) ([]MarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name
		FROM qnm.marine_slip WHERE line_count = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSlipByLineCount: %w", err)
	}
	defer rows.Close()
	var out []MarineSlip
	for rows.Next() {
		var r MarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.RatePct, &r.VoyageRef, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineSlipBySlipNo2 returns every marine slip matching the slip no.
func (s *Store) FindMarineSlipBySlipNo2(ctx context.Context, slipNo string) ([]MarineSlip, error) {
	const q = `SELECT slip_no, marine_ref, rate_pct, voyage_ref, tax_amount, insured_name
		FROM qnm.marine_slip WHERE slip_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, slipNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineSlipBySlipNo2: %w", err)
	}
	defer rows.Close()
	var out []MarineSlip
	for rows.Next() {
		var r MarineSlip
		if err := rows.Scan(&r.SlipNo, &r.MarineRef, &r.RatePct, &r.VoyageRef, &r.TaxAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

