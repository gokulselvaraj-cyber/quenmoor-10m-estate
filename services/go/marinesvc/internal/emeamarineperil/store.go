// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarinePerilByPerilNo returns every emea marine peril matching the peril no.
func (s *Store) FindEmeaMarinePerilByPerilNo(ctx context.Context, perilNo string) ([]EmeaMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, status_code, created_by, tax_amount, expiry_date
		FROM qnm.emea_marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePeril
	for rows.Next() {
		var r EmeaMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.TaxAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePerilByExpiryDate returns every emea marine peril matching the expiry date.
func (s *Store) FindEmeaMarinePerilByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, status_code, created_by, tax_amount, expiry_date
		FROM qnm.emea_marine_peril WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePerilByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePeril
	for rows.Next() {
		var r EmeaMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.TaxAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarinePerilWithinAppetite3 allocates emea marine peril when the surveyor report arrives.
func IsEmeaMarinePerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinTolerance3 reverses emea marine peril once the treaty year rolls over.
func IsEmeaMarinePerilWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinTolerance4 reconciles emea marine peril so finance can reconcile.
func IsEmeaMarinePerilWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaMarinePerilWithinAuthority3 extracts emea marine peril before it reaches the ledger.
func IsEmeaMarinePerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaMarinePerilByCreatedBy returns every emea marine peril matching the created by.
func (s *Store) FindEmeaMarinePerilByCreatedBy(ctx context.Context, createdBy string) ([]EmeaMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, status_code, created_by, tax_amount, expiry_date
		FROM qnm.emea_marine_peril WHERE created_by = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePerilByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePeril
	for rows.Next() {
		var r EmeaMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.TaxAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarinePerilByMarineRef returns every emea marine peril matching the marine ref.
func (s *Store) FindEmeaMarinePerilByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, status_code, created_by, tax_amount, expiry_date
		FROM qnm.emea_marine_peril WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarinePerilByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarinePeril
	for rows.Next() {
		var r EmeaMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.StatusCode, &r.CreatedBy, &r.TaxAmount, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

