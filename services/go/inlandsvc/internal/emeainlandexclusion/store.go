// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandexclusion

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea inland exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandExclusionByExclusionNo returns every emea inland exclusion matching the exclusion no.
func (s *Store) FindEmeaInlandExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaInlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, reserve_amount, net_amount, line_count, lien_flag
		FROM qnm.emea_inland_exclusion WHERE exclusion_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExclusion
	for rows.Next() {
		var r EmeaInlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.ReserveAmount, &r.NetAmount, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandExclusionByApprovedFlag returns every emea inland exclusion matching the approved flag.
func (s *Store) FindEmeaInlandExclusionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]EmeaInlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, reserve_amount, net_amount, line_count, lien_flag
		FROM qnm.emea_inland_exclusion WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExclusionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExclusion
	for rows.Next() {
		var r EmeaInlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.ReserveAmount, &r.NetAmount, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandExclusionByExpiryDate returns every emea inland exclusion matching the expiry date.
func (s *Store) FindEmeaInlandExclusionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaInlandExclusion, error) {
	const q = `SELECT exclusion_no, inland_ref, reserve_amount, net_amount, line_count, lien_flag
		FROM qnm.emea_inland_exclusion WHERE expiry_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandExclusionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandExclusion
	for rows.Next() {
		var r EmeaInlandExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.InlandRef, &r.ReserveAmount, &r.NetAmount, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandExclusionWithinLimit validates emea inland exclusion once the treaty year rolls over.
func IsEmeaInlandExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandExclusionWithinLimit2 loads emea inland exclusion ahead of the audit cut-off.
func IsEmeaInlandExclusionWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaInlandExclusionWithinLimit3 validates emea inland exclusion for the quarter-end accrual.
func IsEmeaInlandExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

