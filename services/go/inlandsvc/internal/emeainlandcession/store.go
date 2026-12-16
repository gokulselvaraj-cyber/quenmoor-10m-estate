// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandCessionByCessionNo returns every emea inland cession matching the cession no.
func (s *Store) FindEmeaInlandCessionByCessionNo(ctx context.Context, cessionNo string) ([]EmeaInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, deductible_amount, gross_weight_kg, created_by, remarks
		FROM qnm.emea_inland_cession WHERE cession_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCession
	for rows.Next() {
		var r EmeaInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CreatedBy, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCessionByRemarks returns every emea inland cession matching the remarks.
func (s *Store) FindEmeaInlandCessionByRemarks(ctx context.Context, remarks string) ([]EmeaInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, deductible_amount, gross_weight_kg, created_by, remarks
		FROM qnm.emea_inland_cession WHERE remarks = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCession
	for rows.Next() {
		var r EmeaInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CreatedBy, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCessionByCreatedBy returns every emea inland cession matching the created by.
func (s *Store) FindEmeaInlandCessionByCreatedBy(ctx context.Context, createdBy string) ([]EmeaInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, deductible_amount, gross_weight_kg, created_by, remarks
		FROM qnm.emea_inland_cession WHERE created_by = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCession
	for rows.Next() {
		var r EmeaInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CreatedBy, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandCessionByCancelledFlag returns every emea inland cession matching the cancelled flag.
func (s *Store) FindEmeaInlandCessionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaInlandCession, error) {
	const q = `SELECT cession_no, inland_ref, deductible_amount, gross_weight_kg, created_by, remarks
		FROM qnm.emea_inland_cession WHERE cancelled_flag = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandCessionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandCession
	for rows.Next() {
		var r EmeaInlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.DeductibleAmount, &r.GrossWeightKg, &r.CreatedBy, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandCessionWithinTolerance2 recalculates emea inland cession after the broker amends the slip.
func IsEmeaInlandCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCessionWithinLimit3 archives emea inland cession when the vessel changes flag.
func IsEmeaInlandCessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCessionWithinLimit4 extracts emea inland cession for the monthly bordereau.
func IsEmeaInlandCessionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandCessionWithinAuthority2 validates emea inland cession for the quarter-end accrual.
func IsEmeaInlandCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

