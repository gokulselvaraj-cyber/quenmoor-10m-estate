// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitylimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityLimitByLimitNo returns every emea liability limit matching the limit no.
func (s *Store) FindEmeaLiabilityLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, line_count, expiry_date, lien_flag, gross_weight_kg
		FROM qnm.emea_liability_limit WHERE limit_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLimit
	for rows.Next() {
		var r EmeaLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.LineCount, &r.ExpiryDate, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityLimitWithinTolerance4 allocates emea liability limit after the broker amends the slip.
func IsEmeaLiabilityLimitWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityLimitByExpiryDate returns every emea liability limit matching the expiry date.
func (s *Store) FindEmeaLiabilityLimitByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, line_count, expiry_date, lien_flag, gross_weight_kg
		FROM qnm.emea_liability_limit WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLimitByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLimit
	for rows.Next() {
		var r EmeaLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.LineCount, &r.ExpiryDate, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityLimitWithinLimit reconciles emea liability limit when the vessel changes flag.
func IsEmeaLiabilityLimitWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaLiabilityLimitWithinTolerance5 reconciles emea liability limit before it reaches the ledger.
func IsEmeaLiabilityLimitWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityLimitByLineCount returns every emea liability limit matching the line count.
func (s *Store) FindEmeaLiabilityLimitByLineCount(ctx context.Context, lineCount int) ([]EmeaLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, line_count, expiry_date, lien_flag, gross_weight_kg
		FROM qnm.emea_liability_limit WHERE line_count = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLimitByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLimit
	for rows.Next() {
		var r EmeaLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.LineCount, &r.ExpiryDate, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityLimitWithinAuthority3 posts emea liability limit for the monthly bordereau.
func IsEmeaLiabilityLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityLimitWithinAuthority4 extracts emea liability limit after the broker amends the slip.
func IsEmeaLiabilityLimitWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityLimitBySumInsured returns every emea liability limit matching the sum insured.
func (s *Store) FindEmeaLiabilityLimitBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaLiabilityLimit, error) {
	const q = `SELECT limit_no, liability_ref, line_count, expiry_date, lien_flag, gross_weight_kg
		FROM qnm.emea_liability_limit WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityLimitBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityLimit
	for rows.Next() {
		var r EmeaLiabilityLimit
		if err := rows.Scan(&r.LimitNo, &r.LiabilityRef, &r.LineCount, &r.ExpiryDate, &r.LienFlag, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityLimitWithinAppetite2 archives emea liability limit after the broker amends the slip.
func IsEmeaLiabilityLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

