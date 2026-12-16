// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityinspection

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads liability inspection data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityInspectionByInspectionNo returns every liability inspection matching the inspection no.
func (s *Store) FindLiabilityInspectionByInspectionNo(ctx context.Context, inspectionNo string) ([]LiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts
		FROM qnm.liability_inspection WHERE inspection_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInspectionByInspectionNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInspection
	for rows.Next() {
		var r LiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.NetAmount, &r.CountryCode, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityInspectionWithinAppetite3 re-rates liability inspection ahead of the audit cut-off.
func IsLiabilityInspectionWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindLiabilityInspectionByUpdatedTs returns every liability inspection matching the updated ts.
func (s *Store) FindLiabilityInspectionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]LiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts
		FROM qnm.liability_inspection WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInspectionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInspection
	for rows.Next() {
		var r LiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.NetAmount, &r.CountryCode, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInspectionByInspectionNo2 returns every liability inspection matching the inspection no.
func (s *Store) FindLiabilityInspectionByInspectionNo2(ctx context.Context, inspectionNo string) ([]LiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts
		FROM qnm.liability_inspection WHERE inspection_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, inspectionNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInspectionByInspectionNo2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInspection
	for rows.Next() {
		var r LiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.NetAmount, &r.CountryCode, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityInspectionByNetAmount returns every liability inspection matching the net amount.
func (s *Store) FindLiabilityInspectionByNetAmount(ctx context.Context, netAmount float64) ([]LiabilityInspection, error) {
	const q = `SELECT inspection_no, liability_ref, net_amount, country_code, currency_code, updated_ts
		FROM qnm.liability_inspection WHERE net_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityInspectionByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []LiabilityInspection
	for rows.Next() {
		var r LiabilityInspection
		if err := rows.Scan(&r.InspectionNo, &r.LiabilityRef, &r.NetAmount, &r.CountryCode, &r.CurrencyCode, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

