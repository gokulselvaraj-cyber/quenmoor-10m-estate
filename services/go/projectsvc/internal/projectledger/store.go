// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectledger

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project ledger data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectLedgerByLedgerNo returns every project ledger matching the ledger no.
func (s *Store) FindProjectLedgerByLedgerNo(ctx context.Context, ledgerNo string) ([]ProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count
		FROM qnm.project_ledger WHERE ledger_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ledgerNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLedgerByLedgerNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectLedger
	for rows.Next() {
		var r ProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.CurrencyCode, &r.CargoClass, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectLedgerByCurrencyCode returns every project ledger matching the currency code.
func (s *Store) FindProjectLedgerByCurrencyCode(ctx context.Context, currencyCode string) ([]ProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count
		FROM qnm.project_ledger WHERE currency_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLedgerByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectLedger
	for rows.Next() {
		var r ProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.CurrencyCode, &r.CargoClass, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectLedgerBySumInsured returns every project ledger matching the sum insured.
func (s *Store) FindProjectLedgerBySumInsured(ctx context.Context, sumInsured float64) ([]ProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count
		FROM qnm.project_ledger WHERE sum_insured = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLedgerBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ProjectLedger
	for rows.Next() {
		var r ProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.CurrencyCode, &r.CargoClass, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectLedgerWithinTolerance2 re-rates project ledger for the nightly close.
func IsProjectLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectLedgerWithinLimit4 reconciles project ledger once the treaty year rolls over.
func IsProjectLedgerWithinLimit4(amount float64, ceiling float64) bool {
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

// FindProjectLedgerByEffectiveDate returns every project ledger matching the effective date.
func (s *Store) FindProjectLedgerByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ProjectLedger, error) {
	const q = `SELECT ledger_no, project_ref, currency_code, cargo_class, effective_date, line_count
		FROM qnm.project_ledger WHERE effective_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindProjectLedgerByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ProjectLedger
	for rows.Next() {
		var r ProjectLedger
		if err := rows.Scan(&r.LedgerNo, &r.ProjectRef, &r.CurrencyCode, &r.CargoClass, &r.EffectiveDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

