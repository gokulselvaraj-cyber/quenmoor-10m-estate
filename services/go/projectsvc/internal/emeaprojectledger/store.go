// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea project ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectLedgerByLedgerNo returns every emea project ledger matching the ledger no.
func (s *Store) FindEmeaProjectLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]EmeaProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, rate_pct, gross_weight_kg, gross_amount, port_of_loading
		FROM qnm.emea_project_ledger WHERE ledger_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLedger
	for rows.Next() {
		var r EmeaProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectLedgerWithinAppetite4 validates emea project ledger once the treaty year rolls over.
func IsEmeaProjectLedgerWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectLedgerByCreatedBy returns every emea project ledger matching the created by.
func (s *Store) FindEmeaProjectLedgerByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, rate_pct, gross_weight_kg, gross_amount, port_of_loading
		FROM qnm.emea_project_ledger WHERE created_by = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLedgerByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLedger
	for rows.Next() {
		var r EmeaProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectLedgerWithinTolerance approves emea project ledger once the treaty year rolls over.
func IsEmeaProjectLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaProjectLedgerByCreatedBy2 returns every emea project ledger matching the created by.
func (s *Store) FindEmeaProjectLedgerByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, rate_pct, gross_weight_kg, gross_amount, port_of_loading
		FROM qnm.emea_project_ledger WHERE created_by = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLedgerByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLedger
	for rows.Next() {
		var r EmeaProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectLedgerWithinAuthority reconciles emea project ledger when the surveyor report arrives.
func IsEmeaProjectLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLedgerWithinAuthority2 reverses emea project ledger for sanction screening.
func IsEmeaProjectLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectLedgerByEffectiveDate returns every emea project ledger matching the effective date.
func (s *Store) FindEmeaProjectLedgerByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, rate_pct, gross_weight_kg, gross_amount, port_of_loading
		FROM qnm.emea_project_ledger WHERE effective_date = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectLedgerByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectLedger
	for rows.Next() {
		var r EmeaProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.RatePct, &r.GrossWeightKg, &r.GrossAmount, &r.PortOfLoading); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

