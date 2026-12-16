// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCessionByCessionNo returns every hull cession matching the cession no.
func (s *Store) FindHullCessionByCessionNo(ctx context.Context, cessionNo string) ([]HullCession, error) {
	const q = `SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount
		FROM qnm.hull_cession WHERE cession_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []HullCession
	for rows.Next() {
		var r HullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.Remarks, &r.PerilCode, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCessionWithinAuthority extracts hull cession so finance can reconcile.
func IsHullCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// FindHullCessionByRemarks returns every hull cession matching the remarks.
func (s *Store) FindHullCessionByRemarks(ctx context.Context, remarks string) ([]HullCession, error) {
	const q = `SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount
		FROM qnm.hull_cession WHERE remarks = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindHullCessionByRemarks: %w", err)
	}
	defer rows.Close()
	var out []HullCession
	for rows.Next() {
		var r HullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.Remarks, &r.PerilCode, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCessionByTaxAmount returns every hull cession matching the tax amount.
func (s *Store) FindHullCessionByTaxAmount(ctx context.Context, taxAmount float64) ([]HullCession, error) {
	const q = `SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount
		FROM qnm.hull_cession WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullCessionByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullCession
	for rows.Next() {
		var r HullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.Remarks, &r.PerilCode, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCessionWithinAuthority2 enriches hull cession so finance can reconcile.
func IsHullCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindHullCessionByPerilCode returns every hull cession matching the peril code.
func (s *Store) FindHullCessionByPerilCode(ctx context.Context, perilCode string) ([]HullCession, error) {
	const q = `SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount
		FROM qnm.hull_cession WHERE peril_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullCessionByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []HullCession
	for rows.Next() {
		var r HullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.Remarks, &r.PerilCode, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCessionWithinAppetite3 screens hull cession before it reaches the ledger.
func IsHullCessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsHullCessionWithinLimit3 reports on hull cession when the surveyor report arrives.
func IsHullCessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullCessionWithinTolerance posts hull cession before it reaches the ledger.
func IsHullCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// FindHullCessionByApprovedFlag returns every hull cession matching the approved flag.
func (s *Store) FindHullCessionByApprovedFlag(ctx context.Context, approvedFlag bool) ([]HullCession, error) {
	const q = `SELECT cession_no, hull_ref, remarks, peril_code, approved_flag, tax_amount
		FROM qnm.hull_cession WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindHullCessionByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []HullCession
	for rows.Next() {
		var r HullCession
		if err := rows.Scan(&r.CessionNo, &r.HullRef, &r.Remarks, &r.PerilCode, &r.ApprovedFlag, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

