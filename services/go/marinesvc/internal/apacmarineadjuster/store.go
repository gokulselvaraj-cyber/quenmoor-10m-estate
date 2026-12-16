// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac marine adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineAdjusterByAdjusterNo returns every apac marine adjuster matching the adjuster no.
func (s *Store) FindApacMarineAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]ApacMarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, expiry_date, port_of_loading, gross_amount, tax_amount
		FROM qnm.apac_marine_adjuster WHERE adjuster_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAdjuster
	for rows.Next() {
		var r ApacMarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.ExpiryDate, &r.PortOfLoading, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarineAdjusterByExpiryDate returns every apac marine adjuster matching the expiry date.
func (s *Store) FindApacMarineAdjusterByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacMarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, expiry_date, port_of_loading, gross_amount, tax_amount
		FROM qnm.apac_marine_adjuster WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineAdjusterByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineAdjuster
	for rows.Next() {
		var r ApacMarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.ExpiryDate, &r.PortOfLoading, &r.GrossAmount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineAdjusterWithinLimit2 screens apac marine adjuster ahead of the audit cut-off.
func IsApacMarineAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinLimit3 flags apac marine adjuster once the treaty year rolls over.
func IsApacMarineAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacMarineAdjusterWithinAuthority3 reconciles apac marine adjuster for the monthly bordereau.
func IsApacMarineAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

